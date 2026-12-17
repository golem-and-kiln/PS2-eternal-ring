#include "er_port_hooks.h"
#include "er_menu_mouse.h"
#include "ps2_recompiled_functions.h"
#include "ps2_recomp_pc_hooks.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>

extern "C" {
#include "port/controls.h"
#include "port/debug.h"
#include "port/host.h"
#include "port/overlay.h"
#include "port/platform.h"
#include "port/savestate.h"
#include "port/settings.h"
void Widescreen_Mark(int what);
}

namespace
{
    // Verified Eternal Ring (SLUS_200.15) EE guest function addresses
    constexpr uint32_t ER_FUNC_DRAW_MENU_OVERLAY = 0x00101C00u;
    constexpr uint32_t ER_FUNC_PLAY_ENDING_STAFF = 0x00103470u;
    constexpr uint32_t ER_FUNC_DISPLAY_SWAP_MAIN = 0x00104300u;
    constexpr uint32_t ER_FUNC_DISPLAY_SWAP_BOTH = 0x00104378u;
    constexpr uint32_t ER_FUNC_RENDER_STAGE_MODELS = 0x00117630u;
    constexpr uint32_t ER_FUNC_UPDATE_PLAYER_INPUT = 0x00119FE0u;
    constexpr uint32_t ER_FUNC_HUD_UPDATE_DRAW = 0x00178C60u;
    constexpr uint32_t ER_FUNC_MOVIE_PLAY_FILE = 0x001C4FF0u;

    // Return addresses inside core_run_title_menu (0x00101F20) calling Display_SwapBuffers (0x00104378)
    constexpr uint32_t ER_RA_TITLE_LOGO_SWAP = 0x00102020u;
    constexpr uint32_t ER_RA_TITLE_SCREEN_SWAP = 0x001023F8u;
    constexpr uint32_t ER_RA_TITLE_MC_PROMPT_SWAP = 0x00102E90u;

    // Verified Eternal Ring RDRAM work structs (symbol_addrs.txt)
    constexpr uint32_t ER_ADDR_GAME_CAMERA = 0x001FF340u;        // rot[0] +0x10 (pitch), rot[1] +0x14 (yaw)
    constexpr uint32_t ER_ADDR_PLAYER_RENDER_WORK = 0x001FF390u; // cam_active u8 +0x100, lock s32 +0x16C, death u16 +0x170
    constexpr uint32_t ER_ADDR_GAME_WORK_STATE = 0x001FF890u;    // clock_pause_b s8 +0x214, cam_anchor u8 +0x21B, pad_lock s8 +0x26C, stream_load s8 +0x26D

    std::atomic<uint32_t> g_er_frame_counter{1};
    std::atomic<uint32_t> g_last_player_input_frame{0};
    std::atomic<uint32_t> g_last_logo_frame{0};
    std::atomic<uint32_t> g_last_title_screen_frame{0};
    std::atomic<uint32_t> g_last_mc_prompt_frame{0};
    std::atomic<bool> g_movie_allow_skip{false};
    std::atomic<bool> g_ending_staff_active{false};

    float g_mouse_yaw_pending = 0.0f;
    float g_mouse_pitch_pending = 0.0f;
    float g_stick_yaw_pending = 0.0f;
    float g_stick_pitch_pending = 0.0f;
    bool g_cam_recenter_requested = false;
    bool g_cutscene_skip_active = false;
    bool g_prev_start_held = false;
    int g_cutscene_skip_gameplay_streak = 0;
    int g_post_skip_suppress_frames = 0;
    double g_cutscene_skip_start_s = 0.0;

    float wrapRadians(float a) noexcept
    {
        constexpr float kPi = 3.14159265358979323846f;
        constexpr float kTwoPi = 6.28318530717958647692f;
        while (a > kPi)
            a -= kTwoPi;
        while (a < -kPi)
            a += kTwoPi;
        return a;
    }

    float readGuestF32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return 0.0f;
        uint32_t bits = 0u;
        std::memcpy(&bits, rdram + off, sizeof(bits));
        float f = 0.0f;
        std::memcpy(&f, &bits, sizeof(f));
        return f;
    }

    void writeGuestF32(uint8_t *rdram, uint32_t addr, float val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return;
        uint32_t bits = 0u;
        std::memcpy(&bits, &val, sizeof(bits));
        std::memcpy(rdram + off, &bits, sizeof(bits));
    }

    uint8_t readGuestU8(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off >= PS2_RAM_SIZE)
            return 0u;
        return rdram[off];
    }

    int32_t readGuestS32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        return static_cast<int32_t>(er_bridge::guestReadU32(rdram, addr));
    }

    uint16_t readGuestU16(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 2u > PS2_RAM_SIZE)
            return 0u;
        uint16_t v = 0u;
        std::memcpy(&v, rdram + off, sizeof(v));
        return v;
    }

    struct GifPacketArg
    {
        int path;
        const uint64_t *qwords;
        size_t bytes;
    };

    void dmacGifSendCb(void *arg)
    {
        const auto *p = static_cast<const GifPacketArg *>(arg);
        port_gs_gif(p->path, p->qwords, p->bytes);
    }

    void sendGifMarker(int path, uint64_t reg, uint64_t value)
    {
        alignas(16) uint64_t pkt[4] = {
            1ull | (1ull << 15) | (1ull << 60),
            0xEull,
            value,
            reg,
        };
        GifPacketArg arg{path, pkt, sizeof(pkt)};
        port_dmac_call(dmacGifSendCb, &arg);
    }

    void tickFrameCommon(uint8_t *rdram)
    {
        g_er_frame_counter.fetch_add(1u, std::memory_order_relaxed);
        ps2_port_hooks::refreshViewScreenMatricesIfChanged(rdram);

        if (g_post_skip_suppress_frames > 0)
            --g_post_skip_suppress_frames;

        if (g_cutscene_skip_active)
        {
            if (er_port_hooks::isInGameplay(rdram))
                ++g_cutscene_skip_gameplay_streak;
            else
                g_cutscene_skip_gameplay_streak = 0;

            const bool reachedPlay = (g_cutscene_skip_gameplay_streak >= 2);
            const bool stopSkip = reachedPlay ||
                                  er_port_hooks::isOnTitleScreen() ||
                                  (port_mpeg_state_busy() != nullptr) ||
                                  ((port_wall_seconds() - g_cutscene_skip_start_s) >= 45.0);
            if (stopSkip)
            {
                g_cutscene_skip_active = false;
                g_cutscene_skip_gameplay_streak = 0;
                g_post_skip_suppress_frames = 6;
                port_set_cutscene_skip(0);
                if (reachedPlay)
                    port_debug_set_message("Cutscene skipped");
            }
        }

        const int inGameplay = er_port_hooks::isInGameplay(rdram) ? 1 : 0;
        float yawDelta = 0.0f;
        float pitchDelta = 0.0f;
        if (inGameplay)
        {
            port_controls_keep_gameplay();
            if (port_controls_take_camera_recenter() != 0)
                g_cam_recenter_requested = true;

            if (port_controls_is_modern() && port_settings.camera_mode >= 1)
            {
                g_mouse_yaw_pending = wrapRadians(g_mouse_yaw_pending + g_stick_yaw_pending);
                g_mouse_pitch_pending = std::clamp(g_mouse_pitch_pending + g_stick_pitch_pending, -1.0f, 1.0f);
            }
            g_stick_yaw_pending = 0.0f;
            g_stick_pitch_pending = 0.0f;

            if (port_mouse_look(1, &yawDelta, &pitchDelta))
            {
                g_mouse_yaw_pending = wrapRadians(g_mouse_yaw_pending + yawDelta);
                g_mouse_pitch_pending = std::clamp(g_mouse_pitch_pending + pitchDelta, -1.0f, 1.0f);
            }
        }
        else
        {
            (void)port_mouse_look(0, &yawDelta, &pitchDelta);
            (void)port_controls_take_gameplay_wheel();
            (void)port_controls_take_camera_recenter();
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_pending = 0.0f;
            g_stick_yaw_pending = 0.0f;
            g_stick_pitch_pending = 0.0f;
            g_cam_recenter_requested = false;
        }

        er_menu_mouse::onFrameEnd(rdram);
    }

    void guestErSwapMainOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        tickFrameCommon(rdram);
        sub_00104300_0x104300(rdram, ctx, runtime);
    }

    void guestErSwapBothOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        const uint32_t ra = getRegU32(ctx, 31);
        if (ra == ER_RA_TITLE_LOGO_SWAP)
        {
            g_last_logo_frame.store(curFrame, std::memory_order_relaxed);
            g_ending_staff_active.store(false, std::memory_order_relaxed);
        }
        else if (ra == ER_RA_TITLE_SCREEN_SWAP)
        {
            g_last_title_screen_frame.store(curFrame, std::memory_order_relaxed);
            g_ending_staff_active.store(false, std::memory_order_relaxed);
        }
        else if (ra == ER_RA_TITLE_MC_PROMPT_SWAP)
        {
            g_last_mc_prompt_frame.store(curFrame, std::memory_order_relaxed);
        }

        tickFrameCommon(rdram);
        sub_00104378_0x104378(rdram, ctx, runtime);
    }

    void guestErUpdatePlayerInputOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        g_last_player_input_frame.store(curFrame, std::memory_order_relaxed);
        g_ending_staff_active.store(false, std::memory_order_relaxed);

        if (er_port_hooks::isInGameplay(rdram))
        {
            if (g_cam_recenter_requested)
            {
                g_cam_recenter_requested = false;
                g_mouse_yaw_pending = 0.0f;
                g_mouse_pitch_pending = 0.0f;
                writeGuestF32(rdram, ER_ADDR_GAME_CAMERA + 0x10u, 0.0f);
            }

            const float yawDelta = g_mouse_yaw_pending;
            const float pitchDelta = g_mouse_pitch_pending;
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_pending = 0.0f;

            // Eternal Ring: rot[0] negative = look up; rot[1] negative = turn right
            if (std::fabs(pitchDelta) > 1e-6f)
            {
                const float curPitch = readGuestF32(rdram, ER_ADDR_GAME_CAMERA + 0x10u);
                if (std::isfinite(curPitch))
                {
                    const float nextPitch = std::clamp(curPitch - pitchDelta, -1.0f, 1.0f);
                    writeGuestF32(rdram, ER_ADDR_GAME_CAMERA + 0x10u, nextPitch);
                }
            }
            if (std::fabs(yawDelta) > 1e-6f)
            {
                const float curYaw = readGuestF32(rdram, ER_ADDR_GAME_CAMERA + 0x14u);
                if (std::isfinite(curYaw))
                {
                    const float nextYaw = wrapRadians(curYaw - yawDelta);
                    writeGuestF32(rdram, ER_ADDR_GAME_CAMERA + 0x14u, nextYaw);
                }
            }
        }
        else
        {
            g_mouse_yaw_pending = 0.0f;
            g_mouse_pitch_pending = 0.0f;
            g_cam_recenter_requested = false;
        }

        sub_00119FE0_0x119fe0(rdram, ctx, runtime);
    }

    template <PS2Runtime::RecompiledFunction OrigFn, int MarkMode>
    void guestErWidescreenWrap(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t retAddr = getRegU32(ctx, 31);
        Widescreen_Mark(MarkMode);
        OrigFn(rdram, ctx, runtime);
        if (ctx->pc == retAddr)
            Widescreen_Mark(PORT_WIDESCREEN_3D);
    }

    void guestErMoviePlayFileOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t retAddr = getRegU32(ctx, 31);
        SET_GPR_S32(ctx, 7, 1);
        g_movie_allow_skip.store(true, std::memory_order_relaxed);

        Widescreen_Mark(PORT_WIDESCREEN_2D);
        sub_001C4FF0_0x1c4ff0(rdram, ctx, runtime);
        if (ctx->pc == retAddr)
            Widescreen_Mark(PORT_WIDESCREEN_3D);
    }

    void guestErPlayEndingStaffOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t retAddr = getRegU32(ctx, 31);
        g_ending_staff_active.store(true, std::memory_order_relaxed);
        sub_00103470_0x103470(rdram, ctx, runtime);
        if (ctx->pc == retAddr)
            g_ending_staff_active.store(false, std::memory_order_relaxed);
    }

    void guestErRenderStageModelsOverride(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        if (g_cutscene_skip_active && (g_er_frame_counter.load(std::memory_order_relaxed) & 31u) != 0u)
        {
            ctx->pc = getRegU32(ctx, 31);
            return;
        }
        sub_00117630_0x117630(rdram, ctx, runtime);
    }
} // namespace

extern "C" void Widescreen_Mark(int what)
{
    if (!port_widescreen())
        return;
    sendGifMarker(2, PORT_GS_REG_WIDESCREEN, static_cast<uint64_t>(static_cast<uint32_t>(what)));
}

extern "C" uint32_t er_game_frame_counter(void)
{
    return g_er_frame_counter.load(std::memory_order_relaxed);
}

extern "C" int er_is_in_gameplay_c(void)
{
    return er_port_hooks::isInGameplay(ee_ram) ? 1 : 0;
}

namespace er_port_hooks
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn))
    {
        if (!installer)
            return;

        installer(ER_FUNC_DISPLAY_SWAP_MAIN, guestErSwapMainOverride);
        installer(ER_FUNC_DISPLAY_SWAP_BOTH, guestErSwapBothOverride);
        installer(ER_FUNC_RENDER_STAGE_MODELS, guestErRenderStageModelsOverride);
        installer(ER_FUNC_UPDATE_PLAYER_INPUT, guestErUpdatePlayerInputOverride);
        installer(ER_FUNC_DRAW_MENU_OVERLAY, guestErWidescreenWrap<sub_00101C00_0x101c00, PORT_WIDESCREEN_2D>);
        installer(ER_FUNC_HUD_UPDATE_DRAW, guestErWidescreenWrap<sub_00178C60_0x178c60, PORT_WIDESCREEN_2D>);
        installer(ER_FUNC_MOVIE_PLAY_FILE, guestErMoviePlayFileOverride);
        installer(ER_FUNC_PLAY_ENDING_STAFF, guestErPlayEndingStaffOverride);

        er_menu_mouse::installHooks(installer);
    }

    bool isInGameplay(const uint8_t *rdram) noexcept
    {
        if (!rdram || port_mpeg_state_busy() != nullptr)
            return false;

        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        const uint32_t inputFrame = g_last_player_input_frame.load(std::memory_order_relaxed);
        if (inputFrame == 0u || (curFrame - inputFrame) > 2u)
            return false;

        const uint32_t titleFrame = g_last_title_screen_frame.load(std::memory_order_relaxed);
        const uint32_t logoFrame = g_last_logo_frame.load(std::memory_order_relaxed);
        const uint32_t mcFrame = g_last_mc_prompt_frame.load(std::memory_order_relaxed);
        if ((titleFrame != 0u && (curFrame - titleFrame) <= 2u) ||
            (logoFrame != 0u && (curFrame - logoFrame) <= 2u) ||
            (mcFrame != 0u && (curFrame - mcFrame) <= 2u))
            return false;

        const uint8_t clockPause = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x214u);
        const uint8_t camAnchor = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x21Bu);
        const uint8_t padLocked = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x26Cu);
        const uint8_t streamLoad = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x26Du);
        const uint8_t camActive = readGuestU8(rdram, ER_ADDR_PLAYER_RENDER_WORK + 0x100u);
        const int32_t inputLockTimer = readGuestS32(rdram, ER_ADDR_PLAYER_RENDER_WORK + 0x16Cu);
        const uint16_t deathCounter = readGuestU16(rdram, ER_ADDR_PLAYER_RENDER_WORK + 0x170u);

        return clockPause == 0u && camAnchor == 0u && padLocked == 0u && streamLoad == 0u &&
               camActive == 0u && inputLockTimer == 0 && deathCounter == 0u;
    }

    bool isInCutscene(const uint8_t *rdram) noexcept
    {
        if (!rdram || port_mpeg_state_busy() != nullptr)
            return false;

        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        const uint32_t titleFrame = g_last_title_screen_frame.load(std::memory_order_relaxed);
        const uint32_t logoFrame = g_last_logo_frame.load(std::memory_order_relaxed);
        const uint32_t mcFrame = g_last_mc_prompt_frame.load(std::memory_order_relaxed);
        if ((titleFrame != 0u && (curFrame - titleFrame) <= 2u) ||
            (logoFrame != 0u && (curFrame - logoFrame) <= 2u) ||
            (mcFrame != 0u && (curFrame - mcFrame) <= 2u))
            return false;

        const uint32_t inputFrame = g_last_player_input_frame.load(std::memory_order_relaxed);
        if (inputFrame == 0u || (curFrame - inputFrame) > 4u)
            return false;

        const uint8_t clockPause = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x214u);
        const uint8_t camAnchor = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x21Bu);
        const uint8_t letterbox = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x21Cu);
        const uint8_t padLocked = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x26Cu);
        const uint8_t streamLoad = readGuestU8(rdram, ER_ADDR_GAME_WORK_STATE + 0x26Du);
        const uint8_t camActive = readGuestU8(rdram, ER_ADDR_PLAYER_RENDER_WORK + 0x100u);
        const uint16_t deathCounter = readGuestU16(rdram, ER_ADDR_PLAYER_RENDER_WORK + 0x170u);

        return camAnchor == 0u && padLocked == 0u && streamLoad == 0u && deathCounter == 0u &&
               (letterbox != 0u || (clockPause != 0u && camActive != 0u));
    }

    bool isIntroOrCreditsSkipAllowed() noexcept
    {
        if (port_mpeg_state_busy() != nullptr)
            return g_movie_allow_skip.load(std::memory_order_relaxed) ||
                   g_ending_staff_active.load(std::memory_order_relaxed);

        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        const uint32_t logoFrame = g_last_logo_frame.load(std::memory_order_relaxed);
        return logoFrame != 0u && (curFrame - logoFrame) <= 2u;
    }

    bool isOnTitleScreen() noexcept
    {
        if (port_mpeg_state_busy() != nullptr)
            return false;
        const uint32_t curFrame = g_er_frame_counter.load(std::memory_order_relaxed);
        const uint32_t titleFrame = g_last_title_screen_frame.load(std::memory_order_relaxed);
        return titleFrame != 0u && (curFrame - titleFrame) <= 2u;
    }

    void applyModernPadHooks(uint8_t *rdram, uint8_t *padBuf) noexcept
    {
        if (!padBuf || padBuf[0] != 0u)
            return;

        er_menu_mouse::applyPadHooks(rdram, padBuf);

        const uint16_t rawLow = static_cast<uint16_t>(padBuf[2]) | (static_cast<uint16_t>(padBuf[3]) << 8);
        uint16_t held = static_cast<uint16_t>((~rawLow) & 0xFFFFu);
        const bool startHeld = (held & 0x0008u) != 0u;
        if (startHeld && !g_prev_start_held && !port_overlay_open() && !g_cutscene_skip_active && isInCutscene(rdram))
        {
            g_cutscene_skip_active = true;
            g_cutscene_skip_gameplay_streak = 0;
            g_cutscene_skip_start_s = port_wall_seconds();
            port_set_cutscene_skip(1);
            port_debug_set_message("Skipping cutscene...");
        }
        g_prev_start_held = startHeld;

        if (g_cutscene_skip_active)
        {
            held &= static_cast<uint16_t>(~0x0008u);
            if ((g_er_frame_counter.load(std::memory_order_relaxed) & 1u) != 0u)
                held |= 0x4000u;
            const uint16_t outLow = static_cast<uint16_t>(~held);
            padBuf[2] = static_cast<uint8_t>(outLow & 0xFFu);
            padBuf[3] = static_cast<uint8_t>((outLow >> 8) & 0xFFu);
            return;
        }
        if (g_post_skip_suppress_frames > 0)
        {
            held &= static_cast<uint16_t>(~(0x0008u | 0x4000u));
            const uint16_t outLow = static_cast<uint16_t>(~held);
            padBuf[2] = static_cast<uint8_t>(outLow & 0xFFu);
            padBuf[3] = static_cast<uint8_t>((outLow >> 8) & 0xFFu);
        }

        if (!isInGameplay(rdram))
            return;

        // Modern 2-axis right analog stick camera when in Modern controller mode
        if (port_controls_is_modern() && port_settings.camera_mode >= 1)
        {
            const float rx = (static_cast<float>(padBuf[4]) - 128.0f) / 127.0f;
            const float ry = (static_cast<float>(padBuf[5]) - 128.0f) / 127.0f;
            const float mag = std::sqrt(rx * rx + ry * ry);
            const float dz = std::clamp(port_settings.deadzone, 0.05f, 0.40f);
            if (mag > dz)
            {
                const float norm = std::clamp((mag - dz) / (1.0f - dz), 0.0f, 1.0f);
                const float curved = std::pow(norm, 1.35f);
                const float ux = rx / mag;
                const float uy = ry / mag;
                const float scale =
                    0.055f * std::clamp(static_cast<float>(port_controls_mouse_sensitivity()), 0.25f, 4.0f);
                const float xSign = port_controls_invert_x() ? -1.0f : 1.0f;
                g_stick_yaw_pending = wrapRadians(g_stick_yaw_pending + ux * xSign * curved * scale);
                const float ySign = port_controls_mouse_invert() ? 1.0f : -1.0f;
                g_stick_pitch_pending =
                    std::clamp(g_stick_pitch_pending + uy * ySign * curved * scale, -1.0f, 1.0f);
            }
            padBuf[4] = 0x80u;
            padBuf[5] = 0x80u;
        }
    }
} // namespace er_port_hooks

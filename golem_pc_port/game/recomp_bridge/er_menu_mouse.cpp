#include "er_menu_mouse.h"
#include "er_port_hooks.h"

#include "ps2_recompiled_functions.h"
#include "ps2_runtime_macros.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstring>

extern "C" {
#include "port/controls.h"
#include "port/platform.h"
}

namespace
{
    constexpr uint32_t ER_FUNC_EFFECT_UPDATE_CONFIG_MENU = 0x0016B6F0u;
    constexpr uint32_t ER_FUNC_ITEM_STEP_LIST_MENU = 0x0016CAC0u;

    constexpr uint32_t ER_ADDR_MC_SAVE_WORK = 0x001FEC00u;         // slot_has_data[2] at +0x4B4
    constexpr uint32_t ER_ADDR_EFFECT_CONFIG_MENUS = 0x00342E80u;  // stride 0x2C8

    // DualShock 2 active-high button masks (matches port/sdk/controls.c)
    constexpr uint16_t ER_PAD_START = 0x0008u;
    constexpr uint16_t ER_PAD_UP = 0x0010u;
    constexpr uint16_t ER_PAD_DOWN = 0x0040u;
    constexpr uint16_t ER_PAD_CROSS = 0x4000u;

    bool g_suppress_cross = false;
    int g_title_hovered_choice = -1;
    bool g_prev_intro_allowed = false;
    bool g_intro_pulse_active = false;
    uint32_t g_last_intro_skip_frame = 0u;
    uint32_t g_local_frame_tick = 0u;
    std::chrono::steady_clock::time_point g_last_intro_skip_time{};

    int8_t readS8(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off >= PS2_RAM_SIZE)
            return 0;
        return static_cast<int8_t>(rdram[off]);
    }

    int16_t readS16(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 2u > PS2_RAM_SIZE)
            return 0;
        int16_t v = 0;
        std::memcpy(&v, rdram + off, sizeof(v));
        return v;
    }

    void writeS16(uint8_t *rdram, uint32_t addr, int16_t val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 2u > PS2_RAM_SIZE)
            return;
        std::memcpy(rdram + off, &val, sizeof(val));
    }

    uint32_t readU32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return 0u;
        uint32_t v = 0u;
        std::memcpy(&v, rdram + off, sizeof(v));
        return v;
    }

    int32_t readS32(const uint8_t *rdram, uint32_t addr) noexcept
    {
        return static_cast<int32_t>(readU32(rdram, addr));
    }

    void writeS32(uint8_t *rdram, uint32_t addr, int32_t val) noexcept
    {
        const uint32_t off = addr & PS2_RAM_MASK;
        if (!rdram || off + 4u > PS2_RAM_SIZE)
            return;
        std::memcpy(rdram + off, &val, sizeof(val));
    }

    bool inRect(float mx, float my, float x, float y, float w, float h) noexcept
    {
        return mx >= x && mx < (x + w) && my >= y && my < (y + h);
    }

    uint16_t readPadHeld(const uint8_t *padBuf) noexcept
    {
        const uint16_t rawLow = static_cast<uint16_t>(padBuf[2]) | (static_cast<uint16_t>(padBuf[3]) << 8);
        return static_cast<uint16_t>((~rawLow) & 0xFFFFu);
    }

    void writePadHeld(uint8_t *padBuf, uint16_t held) noexcept
    {
        const uint16_t outLow = static_cast<uint16_t>(~held);
        padBuf[2] = static_cast<uint8_t>(outLow & 0xFFu);
        padBuf[3] = static_cast<uint8_t>((outLow >> 8) & 0xFFu);
    }

    void suppressCross(uint8_t *padBuf) noexcept
    {
        g_suppress_cross = true;
        port_controls_suppress_menu_cross();
        if (padBuf)
        {
            uint16_t held = readPadHeld(padBuf);
            held &= static_cast<uint16_t>(~ER_PAD_CROSS);
            writePadHeld(padBuf, held);
        }
    }

    void hookEffectConfigMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const int32_t menuId = getRegS32(ctx, 4);
        const int32_t mode = getRegS32(ctx, 5);

        PortMenuMouse m{};
        const bool valid = (port_controls_menu_mouse_state(&m) != 0);
        const int wheel = port_controls_take_menu_wheel();

        if (menuId >= 0 && menuId < 8 && mode != -1)
        {
            const uint32_t menuAddr = ER_ADDR_EFFECT_CONFIG_MENUS + static_cast<uint32_t>(menuId) * 0x2C8u;
            const int state = readS32(rdram, menuAddr + 0x290u);
            const int itemCount = static_cast<int>(readS8(rdram, menuAddr + 0x000u));
            const int openFrames = static_cast<int>(readS8(rdram, menuAddr + 0x001u));
            const int timer = readS32(rdram, menuAddr + 0x2B4u);
            const int width = static_cast<int>(readS16(rdram, menuAddr + 0x002u));

            if (state != 0 && timer > openFrames && itemCount > 0 && itemCount <= 8)
            {
                if (wheel != 0)
                {
                    int cur = readS32(rdram, menuAddr + 0x2B8u);
                    cur = std::clamp(cur - wheel, 0, itemCount - 1);
                    writeS32(rdram, menuAddr + 0x2B8u, cur);
                }

                if (valid)
                {
                    int hit = -1;
                    for (int i = 0; i < itemCount; ++i)
                    {
                        const float bx = static_cast<float>(readS16(rdram, menuAddr + 0x294u + static_cast<uint32_t>(i * 2)));
                        const float byField = static_cast<float>(readS16(rdram, menuAddr + 0x2A4u + static_cast<uint32_t>(i * 2)));
                        const float by448 = byField * 2.0f;
                        const float bw = static_cast<float>(width) + 96.0f;
                        if (inRect(m.x, m.y, bx, by448, bw, 32.0f))
                        {
                            hit = i;
                            break;
                        }
                    }

                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeS32(rdram, menuAddr + 0x2B8u, hit);
                    }
                    else if (m.left_pressed)
                    {
                        g_suppress_cross = true;
                        port_controls_suppress_menu_cross();
                    }
                }
            }
        }

        sub_0016B6F0_0x16b6f0(rdram, ctx, runtime);
    }

    void hookItemListMenu(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
    {
        const uint32_t menuAddr = getRegU32(ctx, 4);
        PortMenuMouse m{};
        const bool valid = (port_controls_menu_mouse_state(&m) != 0);
        const int wheel = port_controls_take_menu_wheel();

        if (menuAddr != 0u)
        {
            const int state = static_cast<int>(readS16(rdram, menuAddr + 0x006u));
            const int flags = readS32(rdram, menuAddr + 0x000u);
            const int posX = static_cast<int>(readS16(rdram, menuAddr + 0x008u));
            const int posY = static_cast<int>(readS16(rdram, menuAddr + 0x00Au));
            const int width = static_cast<int>(readS16(rdram, menuAddr + 0x00Cu));
            const int pageRows = static_cast<int>(readS16(rdram, menuAddr + 0x010u));
            const int itemCount = static_cast<int>(readS16(rdram, menuAddr + 0x012u));

            if (state == 1 && itemCount > 0 && pageRows > 0)
            {
                int scroll = static_cast<int>(readS16(rdram, menuAddr + 0x018u));
                int selected = static_cast<int>(readS16(rdram, menuAddr + 0x014u));

                if (wheel != 0)
                {
                    const int maxScroll = std::max(0, itemCount - pageRows);
                    scroll = std::clamp(scroll - wheel, 0, maxScroll);
                    selected = std::clamp(selected - wheel, 0, itemCount - 1);
                    if (selected < scroll)
                        selected = scroll;
                    if (selected >= scroll + pageRows)
                        selected = scroll + pageRows - 1;
                    writeS16(rdram, menuAddr + 0x018u, static_cast<int16_t>(scroll));
                    writeS16(rdram, menuAddr + 0x014u, static_cast<int16_t>(selected));
                }

                if (valid)
                {
                    const int headerYOff = ((flags & 0x300) != 0) ? 0x14 : 9;
                    const int visLimit = std::min(pageRows, std::max(0, itemCount - scroll));
                    int hit = -1;
                    for (int vis = 0; vis < visLimit; ++vis)
                    {
                        const float rx = static_cast<float>(posX + 8);
                        const float ryField = static_cast<float>(posY + headerYOff + vis * 0x0E);
                        const float rw = static_cast<float>(width + 0x30);
                        if (inRect(m.x, m.y, rx, ryField * 2.0f, rw, 28.0f))
                        {
                            hit = scroll + vis;
                            break;
                        }
                    }

                    if (hit >= 0)
                    {
                        if (m.moved || m.left_pressed)
                            writeS16(rdram, menuAddr + 0x014u, static_cast<int16_t>(hit));
                    }
                    else if (m.left_pressed)
                    {
                        g_suppress_cross = true;
                        port_controls_suppress_menu_cross();
                    }
                }
            }
        }

        sub_0016CAC0_0x16cac0(rdram, ctx, runtime);
    }
} // namespace

namespace er_menu_mouse
{
    void installHooks(void (*installer)(uint32_t addr, PS2Runtime::RecompiledFunction fn))
    {
        if (!installer)
            return;

        installer(ER_FUNC_EFFECT_UPDATE_CONFIG_MENU, hookEffectConfigMenu);
        installer(ER_FUNC_ITEM_STEP_LIST_MENU, hookItemListMenu);
    }

    void applyPadHooks(uint8_t *rdram, uint8_t *padBuf) noexcept
    {
        if (!padBuf)
            return;

        ++g_local_frame_tick;

        PortMenuMouse m{};
        const bool valid = (port_controls_menu_mouse_state(&m) != 0);
        if (g_suppress_cross)
        {
            const uint16_t cur = readPadHeld(padBuf);
            if (!valid || (!m.left_down && (cur & ER_PAD_CROSS) == 0u))
                g_suppress_cross = false;
            else
                suppressCross(padBuf);
        }

        const bool replayOrRecord = (port_options.input != nullptr || port_options.record_input != nullptr);
        if (replayOrRecord)
            return;

        uint16_t held = readPadHeld(padBuf);

        // 1. Opening logos / intro FMVs / credits click & non-modifier any-key skip
        const bool introAllowed = er_port_hooks::isIntroOrCreditsSkipAllowed();
        if (introAllowed)
        {
            if (!g_prev_intro_allowed)
            {
                g_last_intro_skip_frame = g_local_frame_tick;
                g_last_intro_skip_time = std::chrono::steady_clock::now();
                g_intro_pulse_active = false;
            }

            const bool mouseSkip = valid && (m.left_pressed || m.right_pressed);
            const bool keySkip = (port_controls_take_intro_skip_key() != 0);
            if (mouseSkip || keySkip)
            {
                const auto now = std::chrono::steady_clock::now();
                const auto elapsedMs =
                    std::chrono::duration_cast<std::chrono::milliseconds>(now - g_last_intro_skip_time).count();
                if ((g_local_frame_tick - g_last_intro_skip_frame) >= 6u && elapsedMs >= 200)
                {
                    g_last_intro_skip_frame = g_local_frame_tick;
                    g_last_intro_skip_time = now;
                    g_intro_pulse_active = true;
                }
            }

            if (g_intro_pulse_active)
            {
                // Pulse Start + Cross cleanly for one pad poll so both Movie_PlayFile and Logo loop catch it
                held |= (ER_PAD_START | ER_PAD_CROSS);
                g_intro_pulse_active = false;
            }
            writePadHeld(padBuf, held);
        }
        else
        {
            (void)port_controls_take_intro_skip_key();
            g_intro_pulse_active = false;
        }
        g_prev_intro_allowed = introAllowed;

        // 2. Title screen ("New Game" / "Load Game") hitboxes in 640x448 centered space
        if (er_port_hooks::isOnTitleScreen() && valid)
        {
            const bool hasCard =
                (readS32(rdram, ER_ADDR_MC_SAVE_WORK + 0x4B4u) != 0) ||
                (readS32(rdram, ER_ADDR_MC_SAVE_WORK + 0x4B8u) != 0);

            // core_draw_title_button_sprite: X [190..446], Y_448 [288..320] New Game, [320..352] Load Game
            int hit = -1;
            if (inRect(m.x, m.y, 190.0f, 288.0f, 256.0f, 32.0f))
                hit = 0;
            else if (hasCard && inRect(m.x, m.y, 190.0f, 320.0f, 256.0f, 32.0f))
                hit = 1;

            if (hit >= 0)
            {
                if ((m.moved || m.left_pressed) && hasCard && hit != g_title_hovered_choice)
                {
                    g_title_hovered_choice = hit;
                    held |= (hit == 0) ? ER_PAD_UP : ER_PAD_DOWN;
                }
                if (m.left_pressed)
                    held |= ER_PAD_CROSS;
            }
            else if (m.left_pressed)
            {
                held &= static_cast<uint16_t>(~ER_PAD_CROSS);
                suppressCross(padBuf);
            }
            writePadHeld(padBuf, held);
        }
        else if (!er_port_hooks::isOnTitleScreen())
        {
            g_title_hovered_choice = -1;
        }
    }

    void onFrameEnd(uint8_t *rdram) noexcept
    {
        (void)rdram;
        port_controls_menu_mouse_end_frame();
    }
} // namespace er_menu_mouse

/*
 * Canonical 32-bit PS2 Guest RDRAM Offsets & Safe Accessors for Eternal Ring (SLUS_200.15).
 *
 * IMPORTANT (64-bit Windows PC Port vs. 32-bit PS2 EE Guest RDRAM):
 * Golem's PC port (er.exe) is a 64-bit (x64) Windows binary hosting a 32-bit PS2 RDRAM
 * buffer (32 MiB, masked with 0x01FFFFFFu). Because host `void *` is 8 bytes on x64 while
 * PS2 pointers are 4 bytes, NEVER cast `rdram + guest_addr` to a decomp struct containing
 * native C pointer members (`T *` / `void *`) — across Eternal Ring's 489 per-file headers,
 * 1,755 fields shift on x64 if overlaid onto RDRAM.
 *
 * Use these verified 32-bit byte-offset constants + `er_rdram_read_*`/`er_rdram_write_*`
 * helpers (and `ErGuestPtr32` = uint32_t) whenever reading or modifying guest RDRAM.
 */
#ifndef ER_PS2_LAYOUTS_H
#define ER_PS2_LAYOUTS_H

#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t ErGuestPtr32;

#ifndef ER_RDRAM_MASK
#define ER_RDRAM_MASK 0x01FFFFFFu
#endif

#if defined(__cplusplus)
static_assert(sizeof(ErGuestPtr32) == 4u, "PS2 guest pointers must remain 32-bit (4 bytes)");
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(sizeof(ErGuestPtr32) == 4u, "PS2 guest pointers must remain 32-bit (4 bytes)");
#endif

/* Known Eternal Ring PS2 RDRAM global struct base addresses (verified in er_port_hooks / er_menu_mouse) */
#ifndef ER_ADDR_MC_SAVE_WORK
#define ER_ADDR_MC_SAVE_WORK          0x001FEC00u
#endif
#ifndef ER_ADDR_GAME_CAMERA
#define ER_ADDR_GAME_CAMERA           0x001FF340u
#endif
#ifndef ER_ADDR_PLAYER_RENDER_WORK
#define ER_ADDR_PLAYER_RENDER_WORK    0x001FF390u
#endif
#ifndef ER_ADDR_GAME_WORK_STATE
#define ER_ADDR_GAME_WORK_STATE       0x001FF890u
#endif
#ifndef ER_ADDR_EFFECT_CONFIG_MENUS
#define ER_ADDR_EFFECT_CONFIG_MENUS   0x00342E80u
#endif

/* Safe PS2 RDRAM byte-offset read/write helpers (endian-clean, unaligned-safe on x64) */
static inline uint8_t er_rdram_read_u8(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    return rdram[(base + off) & ER_RDRAM_MASK];
}

static inline int8_t er_rdram_read_s8(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    return (int8_t)rdram[(base + off) & ER_RDRAM_MASK];
}

static inline uint16_t er_rdram_read_u16(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    uint16_t v = 0u;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline int16_t er_rdram_read_s16(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    int16_t v = 0;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline uint32_t er_rdram_read_u32(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    uint32_t v = 0u;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline int32_t er_rdram_read_s32(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    int32_t v = 0;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline int64_t er_rdram_read_s64(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    int64_t v = 0;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline float er_rdram_read_f32(const uint8_t *rdram, ErGuestPtr32 base, uint32_t off) {
    float v = 0.0f;
    memcpy(&v, rdram + ((base + off) & ER_RDRAM_MASK), sizeof(v));
    return v;
}

static inline void er_rdram_write_u8(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, uint8_t v) {
    rdram[(base + off) & ER_RDRAM_MASK] = v;
}

static inline void er_rdram_write_s8(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, int8_t v) {
    rdram[(base + off) & ER_RDRAM_MASK] = (uint8_t)v;
}

static inline void er_rdram_write_u16(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, uint16_t v) {
    memcpy(rdram + ((base + off) & ER_RDRAM_MASK), &v, sizeof(v));
}

static inline void er_rdram_write_s16(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, int16_t v) {
    memcpy(rdram + ((base + off) & ER_RDRAM_MASK), &v, sizeof(v));
}

static inline void er_rdram_write_u32(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, uint32_t v) {
    memcpy(rdram + ((base + off) & ER_RDRAM_MASK), &v, sizeof(v));
}

static inline void er_rdram_write_s32(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, int32_t v) {
    memcpy(rdram + ((base + off) & ER_RDRAM_MASK), &v, sizeof(v));
}

static inline void er_rdram_write_f32(uint8_t *rdram, ErGuestPtr32 base, uint32_t off, float v) {
    memcpy(rdram + ((base + off) & ER_RDRAM_MASK), &v, sizeof(v));
}

/* -------------------------------------------------------------------------
 * GameWorkState (base ER_ADDR_GAME_WORK_STATE = 0x001FF890u)
 * ------------------------------------------------------------------------- */
#define ER_GAME_WORK_OFF_LEVEL             0x000u /* s16 */
#define ER_GAME_WORK_OFF_CUR_HP            0x004u /* s16 */
#define ER_GAME_WORK_OFF_MAX_HP            0x006u /* s16 / u16 */
#define ER_GAME_WORK_OFF_CUR_MP            0x008u /* s16 / u16 */
#define ER_GAME_WORK_OFF_MAX_MP            0x00Au /* s16 / u16 */
#define ER_GAME_WORK_OFF_EXP               0x00Cu /* s32 */
#define ER_GAME_WORK_OFF_SPELL_CHARGE      0x014u /* s16 */
#define ER_GAME_WORK_OFF_SPELL_COOLDOWN    0x016u /* s16 / u16 */
#define ER_GAME_WORK_OFF_NEXT_EXP          0x018u /* s32 */
#define ER_GAME_WORK_OFF_SOUND_VOLUMES     0x01Cu /* u8[2] */
#define ER_GAME_WORK_OFF_SOUND_MONO        0x01Eu /* u8 */
#define ER_GAME_WORK_OFF_CONTROL_SCHEME    0x01Fu /* u8 */
#define ER_GAME_WORK_OFF_ELEM_EFFECTIVE    0x020u /* s16[8] */
#define ER_GAME_WORK_OFF_ELEM_LEVELS       0x030u /* s16[8] */
#define ER_GAME_WORK_OFF_RING_DISCOVERED   0x060u /* u32[4] */
#define ER_GAME_WORK_OFF_WALK_EFFECT       0x070u /* s8 */
#define ER_GAME_WORK_OFF_RUMBLE_ENABLED    0x071u /* s8 */
#define ER_GAME_WORK_OFF_SPELL_BAR_TRIG    0x072u /* s8 */
#define ER_GAME_WORK_OFF_PRESSURE_MODE     0x073u /* s8 */
#define ER_GAME_WORK_OFF_ANALOG_SENS       0x074u /* s8 */
#define ER_GAME_WORK_OFF_HUD_OPACITY       0x075u /* s8 */
#define ER_GAME_WORK_OFF_PREV_PRESSURE     0x076u /* u8 */
#define ER_GAME_WORK_OFF_SPELL_CHARGE_TMR  0x080u /* u16 */
#define ER_GAME_WORK_OFF_HUD_FRAME_TICKS   0x088u /* s64 */
#define ER_GAME_WORK_OFF_ELEM_BASE         0x090u /* s16[8] */
#define ER_GAME_WORK_OFF_HUD_STATUS_CUR    0x200u /* s32 */
#define ER_GAME_WORK_OFF_HUD_STATUS_PREV   0x204u /* s32 */
#define ER_GAME_WORK_OFF_BOOT_FLAGS        0x208u /* u8[4] */
#define ER_GAME_WORK_OFF_DAMAGE_FLASH_TMR  0x20Cu /* u16 */
#define ER_GAME_WORK_OFF_FRAME_RESET_FLAG  0x20Eu /* s16 */
#define ER_GAME_WORK_OFF_ROOM_ID           0x210u /* s16 / u16 */
#define ER_GAME_WORK_OFF_CLOCK_PAUSE_A     0x213u /* s8 */
#define ER_GAME_WORK_OFF_CLOCK_PAUSE_B     0x214u /* s8 */
#define ER_GAME_WORK_OFF_FADE_MODE         0x215u /* s8 */
#define ER_GAME_WORK_OFF_FADE_ALPHA        0x216u /* s16 */
#define ER_GAME_WORK_OFF_FADE_SPEED        0x218u /* s8 */
#define ER_GAME_WORK_OFF_ACTIVE_ZONE       0x219u /* s8 */
#define ER_GAME_WORK_OFF_CAM_ANCHOR_A      0x21Au /* s8 / u8 */
#define ER_GAME_WORK_OFF_CAM_ANCHOR_B      0x21Bu /* s8 / u8 */
#define ER_GAME_WORK_OFF_LETTERBOX_ON      0x21Cu /* s8 */
#define ER_GAME_WORK_OFF_LETTERBOX_TOP     0x21Du /* u8 */
#define ER_GAME_WORK_OFF_LETTERBOX_BOTTOM  0x21Eu /* u8 */
#define ER_GAME_WORK_OFF_EQUIP_MAG_COUNT   0x260u /* u8 */
#define ER_GAME_WORK_OFF_ACTIVE_SPELL_SLOT 0x261u /* u8 */
#define ER_GAME_WORK_OFF_EQUIPPED_SPELLS   0x262u /* u8[10] */
#define ER_GAME_WORK_OFF_STREAM_LOCK_FLAGS 0x26Cu /* u16 */
#define ER_GAME_WORK_OFF_STREAM_LOAD_STATE 0x26Du /* s8 */
#define ER_GAME_WORK_OFF_QUICK_ITEM_ID     0x26Eu /* s16 */
#define ER_GAME_WORK_OFF_PREV_ROOM_ID      0x270u /* s16 / u16 */
#define ER_GAME_WORK_OFF_COOLDOWN_TIMERS   0x272u /* s16[8] */
#define ER_GAME_WORK_OFF_PREV_STATE_282    0x282u /* u16 */
#define ER_GAME_WORK_OFF_MENU_MODE_TRIG    0x284u /* s8 */
#define ER_GAME_WORK_OFF_EXP_STEP_COUNTER  0x285u /* s8 */
#define ER_GAME_WORK_OFF_MODE_FLAGS        0x288u /* u32 */
#define ER_GAME_WORK_OFF_CUR_STATE_28C     0x28Cu /* u16 */
#define ER_GAME_WORK_OFF_DIALOG_ID         0x28Eu /* u16 */
#define ER_GAME_WORK_OFF_PLAY_TIME_FRAMES  0x290u /* s32 */
#define ER_GAME_WORK_OFF_OVERLAY_QUEUE     0x294u /* u8[4] */

/* -------------------------------------------------------------------------
 * Actor (32-bit PS2 offsets — pointer fields at 0x00C, 0x0E0, 0x0E4, 0x0FC, 0x11C
 * cause +4..+20 byte drift on x64 if overlaid as native C structs; use these offsets!)
 * ------------------------------------------------------------------------- */
#define ER_ACTOR_OFF_FLAGS                 0x002u /* u16 */
#define ER_ACTOR_OFF_BONE_COUNT            0x004u /* u16 */
#define ER_ACTOR_OFF_CTRL_PTR              0x00Cu /* ErGuestPtr32 */
#define ER_ACTOR_OFF_POS_VEC4              0x090u /* f32[4] */
#define ER_ACTOR_OFF_ROT_VEC4              0x0A0u /* f32[4] */
#define ER_ACTOR_OFF_SCALE_VEC4            0x0B0u /* f32[4] */
#define ER_ACTOR_OFF_BONES_OR_MODEL_PTR    0x0E0u /* ErGuestPtr32 */
#define ER_ACTOR_OFF_ANIM_BANK_PTR         0x0E4u /* ErGuestPtr32 */
#define ER_ACTOR_OFF_SUB_FLAGS             0x0E8u /* u16 */
#define ER_ACTOR_OFF_FLAGS2                0x0EAu /* u16 */
#define ER_ACTOR_OFF_PARAMS_OR_INFO_PTR    0x0FCu /* ErGuestPtr32 */
#define ER_ACTOR_OFF_RANGE_SQ              0x110u /* f32 */
#define ER_ACTOR_OFF_RADIUS_OR_EXTRA_Y     0x114u /* f32 */
#define ER_ACTOR_OFF_HEIGHT_OR_EXTRA_Z     0x118u /* f32 */
#define ER_ACTOR_OFF_MODEL_OR_DATA_PTR     0x11Cu /* ErGuestPtr32 / s32 */
#define ER_ACTOR_OFF_ROAM_BOUNDS           0x120u /* f32[4] */
#define ER_ACTOR_OFF_CLIP_OR_TURN_LIMIT    0x12Cu /* f32 */
#define ER_ACTOR_OFF_ENGAGE_RANGE          0x130u /* f32 */
#define ER_ACTOR_OFF_LOOP_MASK             0x146u /* u8 */
#define ER_ACTOR_OFF_STATE_FLAGS           0x147u /* u8 */
#define ER_ACTOR_OFF_CHANNEL_ANIMS         0x148u /* u8[8] */
#define ER_ACTOR_OFF_DEATH_TIMER           0x150u /* s16 / u16 */
#define ER_ACTOR_OFF_HIT_FLASH_TIMER       0x152u /* s16 */
#define ER_ACTOR_OFF_MODEL_INDEX           0x158u /* u16 */
#define ER_ACTOR_OFF_ANIM_SPEED            0x15Cu /* f32 */

/* -------------------------------------------------------------------------
 * ListMenu (common 32-bit PS2 layout across shop / save / ring extract / config menus)
 * ------------------------------------------------------------------------- */
#define ER_LIST_MENU_OFF_FLAGS             0x000u /* u32 */
#define ER_LIST_MENU_OFF_STEP              0x004u /* s16 */
#define ER_LIST_MENU_OFF_STATE             0x006u /* s16 */
#define ER_LIST_MENU_OFF_POS_X             0x008u /* s16 */
#define ER_LIST_MENU_OFF_POS_Y             0x00Au /* s16 */
#define ER_LIST_MENU_OFF_WIDTH             0x00Cu /* s16 */
#define ER_LIST_MENU_OFF_HEIGHT            0x00Eu /* s16 */
#define ER_LIST_MENU_OFF_PAGE_ROWS         0x010u /* s16 */
#define ER_LIST_MENU_OFF_ITEM_COUNT        0x012u /* s16 */
#define ER_LIST_MENU_OFF_SELECTED          0x014u /* s16 */
#define ER_LIST_MENU_OFF_PREV_SELECTED     0x016u /* s16 */
#define ER_LIST_MENU_OFF_SCROLL            0x018u /* s16 */
#define ER_LIST_MENU_OFF_ICON_ID           0x01Au /* s16 */
#define ER_LIST_MENU_OFF_RESULT            0x01Cu /* s32 */

/* -------------------------------------------------------------------------
 * GameCamera (base ER_ADDR_GAME_CAMERA = 0x001FF340u)
 * ------------------------------------------------------------------------- */
#define ER_CAMERA_OFF_POS_VEC4             0x000u /* f32[4] */
#define ER_CAMERA_OFF_ROT_VEC4             0x010u /* f32[4] */
#define ER_CAMERA_OFF_ACTIVE_FLAG          0x020u /* s32 */
#define ER_CAMERA_OFF_MODE_FLAG            0x024u /* s8 / u8 */

/* -------------------------------------------------------------------------
 * PlayerRenderWork (base ER_ADDR_PLAYER_RENDER_WORK = 0x001FF390u)
 * ------------------------------------------------------------------------- */
#define ER_PLAYER_RENDER_OFF_RADIUS        0x0DCu /* f32 */
#define ER_PLAYER_RENDER_OFF_HEIGHT        0x0E0u /* f32 */
#define ER_PLAYER_RENDER_OFF_EYE_OFFSET    0x0E4u /* f32 */
#define ER_PLAYER_RENDER_OFF_DEATH_FADE    0x170u /* u16 */

/* -------------------------------------------------------------------------
 * McSaveWork (base ER_ADDR_MC_SAVE_WORK = 0x001FEC00u)
 * ------------------------------------------------------------------------- */
#define ER_MC_SAVE_OFF_FRAME_COUNTER       0x000u /* s32 */
#define ER_MC_SAVE_OFF_MC_STATE            0x004u /* s32 */
#define ER_MC_SAVE_OFF_SYNC_RESULT         0x008u /* s32 */
#define ER_MC_SAVE_OFF_CURRENT_OP          0x010u /* s32 */
#define ER_MC_SAVE_OFF_CARD_TYPE           0x014u /* s32 */
#define ER_MC_SAVE_OFF_FREE_BLOCKS         0x018u /* s32 */
#define ER_MC_SAVE_OFF_PORT                0x01Cu /* s32 */
#define ER_MC_SAVE_OFF_SLOT                0x020u /* s32 */
#define ER_MC_SAVE_OFF_SYNC_CMD            0x024u /* s32 */
#define ER_MC_SAVE_OFF_SYNC_DONE           0x028u /* s32 */
#define ER_MC_SAVE_OFF_FORMAT_STATUS       0x02Cu /* s32 */
#define ER_MC_SAVE_OFF_FILE_COUNT          0x030u /* s32 */
#define ER_MC_SAVE_OFF_INFO_CHECKED        0x034u /* s32 */
#define ER_MC_SAVE_OFF_ACTIVE_SLOT         0x038u /* s32 */
#define ER_MC_SAVE_OFF_SUB_STEP            0x03Cu /* s32 */
#define ER_MC_SAVE_OFF_SLOT_HAS_DATA       0x4B4u /* u8[2] */
#define ER_MC_SAVE_OFF_OP_SEQ              0x4B6u /* s16 */
#define ER_MC_SAVE_OFF_CARD_FREE_KB        0x4B8u /* s32[2] */

#ifdef __cplusplus
}
#endif

#endif /* ER_PS2_LAYOUTS_H */

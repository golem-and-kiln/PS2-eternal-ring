/* Player status ailment queue, EXP/level-up progression, and ring/magic gem crafting. */
#ifndef ER_LIBDEV_PLAYER_GROWTH_CRAFT_H
#define ER_LIBDEV_PLAYER_GROWTH_CRAFT_H

#include "common.h"

typedef struct {
    s16 level;                /* 0x000 */
    u16 pad_02;               /* 0x002 */
    s16 cur_hp;               /* 0x004 */
    s16 max_hp;               /* 0x006 */
    s16 cur_mp;               /* 0x008 */
    s16 max_mp;               /* 0x00A */
    s32 exp;                  /* 0x00C */
    u8 pad_10[0x08];          /* 0x010 */
    s32 next_exp;             /* 0x018 */
    u8 pad_1C[0x14];          /* 0x01C */
    s16 base_elem_levels[8];  /* 0x030 */
    u8 pad_40[0x248];         /* 0x040 */
    u32 mode_flags;           /* 0x288 */
    u8 pad_28C[0x08];         /* 0x28C */
    s8 status_queue[4];       /* 0x294 */
} PlayerGrowthGameWork;

typedef struct {
    s8 element;               /* 0x00 */
    s8 power;                 /* 0x01 */
    u8 pad_02[0x7E];          /* 0x02 */
} CraftGemInfo;

typedef struct {
    u8 pad_00[0x34];          /* 0x00 */
    u8 gem_id;                /* 0x34 */
} CraftGemSlot;

extern PlayerGrowthGameWork game_work_state;
extern s8 player_status_queue[4];
extern s32 level_exp_thresholds[];
extern u8 *magic_info_table;

extern void libdev_recalc_player_elem_stats(void);
extern s32 craft_roll_variant(s32 mode, s32 tier);
extern void item_hud_push_banner_message(const char *text, s32 sound_id);

void player_apply_status_ailment(s32 status_id);
void libdev_add_player_exp(s32 exp_gain, s32 notify);
s32 libdev_craft_ring(CraftGemSlot **gem_slots);
s32 libdev_craft_magic(CraftGemSlot **gem_slots);

#endif

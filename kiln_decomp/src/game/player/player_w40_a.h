/* Player healing spell initialization helper (0x001918B8 - 0x00191907). */
#ifndef ER_PLAYER_PLAYER_W40_A_H
#define ER_PLAYER_PLAYER_W40_A_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x0C]; /* 0x08 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    s32 param_1C;    /* 0x1C */
    u8 pad_20[0x58]; /* 0x20 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x07]; /* 0x79 */
} PlayerW40ASpell;

extern void effect_w45_a_offset_pos_by_rot(PlayerW40ASpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(PlayerW40ASpell *spell);

void player_w40_a_spell_init(PlayerW40ASpell *spell);

#endif

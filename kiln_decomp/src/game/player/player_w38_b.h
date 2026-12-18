/* Player healing ring spell initialization (0x00197390 - 0x001973F3). */
#ifndef ER_PLAYER_PLAYER_W38_B_H
#define ER_PLAYER_PLAYER_W38_B_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x70]; /* 0x08 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x07]; /* 0x79 */
} PlayerW38BSpell;

extern void effect_w29_b_set_spell_faction(PlayerW38BSpell *spell, s32 faction);
extern PlayerW38BSpell *menu_spell_find_matching_slot(PlayerW38BSpell *spell);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 param);
extern void player_heal_ring_spawn_particles(void);

void player_w38_b_heal_init(PlayerW38BSpell *spell);

#endif

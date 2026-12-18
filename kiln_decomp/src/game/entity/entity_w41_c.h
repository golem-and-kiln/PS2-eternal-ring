/* Player HP, MP, and elemental level recovery helpers. */
#ifndef ER_ENTITY_ENTITY_W41_C_H
#define ER_ENTITY_ENTITY_W41_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x04];    /* 0x00 */
    s16 cur_hp;         /* 0x04 */
    s16 max_hp;         /* 0x06 */
    s16 cur_mp;         /* 0x08 */
    s16 max_mp;         /* 0x0A */
    u8 pad_0C[0x24];    /* 0x0C */
    s16 elem_levels[8]; /* 0x30 */
} EntityW41CGameWork;

extern EntityW41CGameWork game_work_state;

extern void libdev_recalc_player_elem_stats(s16 *level_ptr);

void entity_w41_c_add_hp(s32 amount);
void entity_w41_c_add_mp(s32 amount);
void entity_w41_c_add_element_exp(s32 elem_idx, s32 amount);

#endif

/* Player spell state dispatcher. */
#ifndef ER_PLAYER_PLAYER_W30_G_H
#define ER_PLAYER_PLAYER_W30_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    s32 state;       /* 0x18 */
} PlayerW30GSpell;

typedef void (*PlayerW30GStateFunc)(PlayerW30GSpell *spell);

extern PlayerW30GStateFunc player_spell_proj_state_funcs[];

extern void effect_w33_c_find_spell_target(void);

void player_w30_g_spell_update(PlayerW30GSpell *spell);

#endif

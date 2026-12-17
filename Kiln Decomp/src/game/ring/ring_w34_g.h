/* Ring W34 G spell update dispatcher. */
#ifndef ER_RING_RING_W34_G_H
#define ER_RING_RING_W34_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x84]; /* 0x1C */
} __attribute__((aligned(8))) RingW34GSpell;

typedef void (*RingW34GStateFunc)(RingW34GSpell *spell);

extern RingW34GStateFunc ring_spark_spell_state_funcs[];

extern void effect_w33_c_find_spell_target(RingW34GSpell *spell);

void ring_w34_g_update_spell(RingW34GSpell *spell);

#endif

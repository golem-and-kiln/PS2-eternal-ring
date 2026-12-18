/* Spell effect W33E state dispatch and initial state handler. */
#ifndef ER_EFFECT_EFFECT_W33_E_H
#define ER_EFFECT_EFFECT_W33_E_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    s32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x84]; /* 0x1C */
} __attribute__((aligned(8))) EffectW33ESpell;

typedef void (*EffectW33EStateFunc)(EffectW33ESpell *spell);

extern EffectW33EStateFunc effect_twin_flare_spell_funcs[];

void effect_w33_e_update(EffectW33ESpell *spell);
void effect_w33_e_state_0(EffectW33ESpell *spell);

#endif

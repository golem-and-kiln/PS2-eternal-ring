/* Spell update state dispatch helper. */
#ifndef ER_EFFECT_EFFECT_W36_C_H
#define ER_EFFECT_EFFECT_W36_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x84]; /* 0x1C */
} __attribute__((aligned(8))) EffectW36CSpell;

typedef void (*EffectW36CSpellFunc)(EffectW36CSpell *spell);

extern EffectW36CSpellFunc effect_w36_c_spell_state_funcs[];

extern void effect_w33_c_find_spell_target(EffectW36CSpell *spell);

void effect_w36_c_spell_update(EffectW36CSpell *spell);

#endif

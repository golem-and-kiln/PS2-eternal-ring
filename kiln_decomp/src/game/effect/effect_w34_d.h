/* Spell B lifecycle initialization and state dispatch helpers. */
#ifndef ER_EFFECT_EFFECT_W34_D_H
#define ER_EFFECT_EFFECT_W34_D_H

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
    u8 pad_1C[0x5C]; /* 0x1C */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW34DSpell;

typedef void (*EffectW34DSpellFunc)(EffectW34DSpell *spell);

extern EffectW34DSpellFunc effect_ember_storm_state_funcs[];

extern void effect_w45_a_offset_pos_by_rot(EffectW34DSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(EffectW34DSpell *spell);
extern void effect_w33_c_find_spell_target(EffectW34DSpell *spell);

void effect_w34_d_spell_b_init(EffectW34DSpell *spell);
void effect_w34_d_spell_b_update(EffectW34DSpell *spell);

#endif

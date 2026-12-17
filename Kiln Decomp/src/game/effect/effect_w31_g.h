/* Spell effect state dispatchers. */
#ifndef ER_EFFECT_EFFECT_W31_G_H
#define ER_EFFECT_EFFECT_W31_G_H

#include "common.h"

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    s32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    u8 pad_1C[0x34];   /* 0x1C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    u32 pad_74;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[2];      /* 0x79 */
    s8 se_slot;        /* 0x7B */
    u8 pad_7C[0x24];   /* 0x7C */
} __attribute__((aligned(8))) EffectW31GSpell;

typedef void (*EffectW31GStateFunc)(EffectW31GSpell *spell);

extern EffectW31GStateFunc effect_dual_burst_state_funcs[];
extern EffectW31GStateFunc effect_ground_dash_state_funcs[];

extern void effect_w33_c_find_spell_target(void);

void effect_w31_g_spell_a_update(EffectW31GSpell *spell);
void effect_w31_g_spell_b_update(EffectW31GSpell *spell);

#endif

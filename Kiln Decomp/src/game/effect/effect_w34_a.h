/* Projectile spell initialization, state dispatcher, and vector setup helpers. */
#ifndef ER_EFFECT_EFFECT_W34_A_H
#define ER_EFFECT_EFFECT_W34_A_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectW34AVec4;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    s32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 move_speed;  /* 0x30 */
    s32 param_34;    /* 0x34 */
    f32 scale;       /* 0x38 */
    u8 pad_3C[0x14]; /* 0x3C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW34ASpell;

typedef void (*EffectW34AUpdateFunc)(EffectW34ASpell *spell);

extern EffectW34AUpdateFunc effect_arc_spell_state_funcs[];
extern const EffectW34AVec4 effect_scale_one_vec4;
extern const EffectW34AVec4 effect_color_128_vec4;

void effect_w34_a_spell_init(EffectW34ASpell *spell);
void effect_w34_a_spell_update(EffectW34ASpell *spell);
void effect_w34_a_spell_noop(EffectW34ASpell *spell);

#endif

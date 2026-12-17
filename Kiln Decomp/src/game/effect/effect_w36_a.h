/* Ground trail and burst particle spell effect initializers. */
#ifndef ER_EFFECT_EFFECT_W36_A_H
#define ER_EFFECT_EFFECT_W36_A_H

#include "common.h"

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectW36AParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectW36AParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    u32 max_timer;   /* 0x10 */
    u32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 spread;      /* 0x30 */
    u8 pad_34[0x44]; /* 0x34 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW36ASpell;

extern EffectW36AParticleParams effect_particle_params;
extern EffectW36AParticleExtra effect_particle_extra;

void effect_w36_a_trail_init(EffectW36ASpell *spell);
void effect_w36_a_burst_init(EffectW36ASpell *spell);

#endif

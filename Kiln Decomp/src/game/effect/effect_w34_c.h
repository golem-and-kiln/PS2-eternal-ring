/* Mist trail, wave spell init, and cluster spell lifecycle helpers. */
#ifndef ER_EFFECT_EFFECT_W34_C_H
#define ER_EFFECT_EFFECT_W34_C_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} EffectW34CVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectW34CParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectW34CParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x14]; /* 0x1C */
    f32 move_speed;  /* 0x30 */
    u8 pad_34[0x1C]; /* 0x34 */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW34CSpell;

extern EffectW34CParticleParams effect_particle_params;
extern EffectW34CParticleExtra effect_particle_extra;
extern const EffectW34CVec4 effect_color_128_vec4;
extern const EffectW34CVec4 effect_vec4_0_1_1_1;
extern u32 game_frame_counter;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void effect_w34_c_spawn_mist_trail(EffectW34CSpell *spell);
void effect_w34_c_wave_spell_init(EffectW34CSpell *spell);
void effect_w34_c_cluster_spell_init(EffectW34CSpell *spell);
void effect_w34_c_cluster_burst_noop(EffectW34CSpell *spell, f32 *pos);

#endif

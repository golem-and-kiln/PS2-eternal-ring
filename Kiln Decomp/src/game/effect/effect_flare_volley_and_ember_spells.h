/* Flare burst, fan volley, pulsing bolt, and shimmer ember spell handlers. */
#ifndef ER_EFFECT_EFFECT_FLARE_VOLLEY_AND_EMBER_SPELLS_H
#define ER_EFFECT_EFFECT_FLARE_VOLLEY_AND_EMBER_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectFlareVolleyVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    union {
        u32 raw;
        u8 bytes[4];
    } ctrl;       /* 0x1C */
} EffectFlareVolleyParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectFlareVolleyParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0x68]; /* 0x0B0 */
    f32 height;      /* 0x118 */
} EffectFlareVolleyActor;

typedef struct {
    EffectFlareVolleyActor *actor; /* 0x00 */
} EffectFlareVolleyTargetSlot;

typedef struct {
    u16 active;                           /* 0x00 */
    u16 spell_id;                         /* 0x02 */
    u32 timer;                            /* 0x04 */
    void *owner;                          /* 0x08 */
    u32 flags;                            /* 0x0C */
    s32 max_timer;                        /* 0x10 */
    s32 sub_timer;                        /* 0x14 */
    s32 state;                            /* 0x18 */
    u8 pad_1C[0x04];                      /* 0x1C */
    EffectFlareVolleyTargetSlot *target;  /* 0x20 */
    u8 pad_24[0x04];                      /* 0x24 */
    u32 state_flags_28;                   /* 0x28 */
    u32 burst_flags;                      /* 0x2C */
    f32 scale;                            /* 0x30 */
    u8 pad_34[0x1C];                      /* 0x34 */
    f32 pos[4];                           /* 0x50 */
    f32 rot[4];                           /* 0x60 */
    s32 kind;                             /* 0x70 */
    void *meta;                           /* 0x74 */
    s8 active_flag;                       /* 0x78 */
    u8 pad_79[0x27];                      /* 0x79 */
} __attribute__((aligned(8))) EffectFlareVolleySpell;

typedef void (*EffectFlareVolleyStateFunc)(EffectFlareVolleySpell *spell);

extern EffectFlareVolleyParticleParams effect_particle_params;
extern EffectFlareVolleyParticleExtra effect_particle_extra;
extern const EffectFlareVolleyVec4 effect_scale_one_vec4;
extern const EffectFlareVolleyVec4 effect_color_127_128_vec4;
extern const f64 effect_ember_accel_scale_dp;
extern EffectFlareVolleyStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 wind_spell_jitter_table[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern EffectFlareVolleySpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectFlareVolleySpell *spell, s32 param, f32 scale);

void effect_radial_spark_explosion_update(EffectFlareVolleySpell *spell);
void effect_flare_ring_burst_update(EffectFlareVolleySpell *spell);
void effect_fan_volley_spell_update(EffectFlareVolleySpell *spell);
void effect_pulsing_bolt_spell_update(EffectFlareVolleySpell *spell);
void effect_shimmer_ember_cloud_update(EffectFlareVolleySpell *spell);

#endif

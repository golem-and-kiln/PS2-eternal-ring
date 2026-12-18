/* Pillar, burst, spark emitter, and floor vortex spell types and update prototypes. */
#ifndef ER_EFFECT_EFFECT_PILLAR_AND_VORTEX_SPELLS_H
#define ER_EFFECT_EFFECT_PILLAR_AND_VORTEX_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectPillarVortexVec4;

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} EffectPillarVortexSplitWord;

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
} EffectPillarVortexParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectPillarVortexParticleExtra;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 spell_id;                     /* 0x02 */
    u32 timer;                        /* 0x04 */
    void *owner;                      /* 0x08 */
    EffectPillarVortexSplitWord flags;/* 0x0C */
    s32 max_timer;                    /* 0x10 */
    u32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    u8 pad_1C[0x14];                  /* 0x1C */
    f32 scale;                        /* 0x30 */
    f32 speed;                        /* 0x34 */
    u8 pad_38[0x18];                  /* 0x38 */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
    s32 kind;                         /* 0x70 */
    void *meta;                       /* 0x74 */
    s8 active_flag;                   /* 0x78 */
    u8 pad_79[0x02];                  /* 0x79 */
    s8 se_slot;                       /* 0x7B */
    u8 pad_7C[0x24];                  /* 0x7C */
} __attribute__((aligned(8))) EffectPillarVortexSpell;

typedef u32 (*EffectPillarVortexMoveFn)(EffectPillarVortexSpell *spell);

extern EffectPillarVortexParticleParams effect_particle_params;
extern EffectPillarVortexParticleExtra effect_particle_extra;
extern const EffectPillarVortexVec4 effect_scale_one_vec4;
extern const EffectPillarVortexVec4 effect_color_128_vec4;
extern const EffectPillarVortexVec4 effect_color_127_128_vec4;
extern const EffectPillarVortexVec4 effect_color_cool_64_vec4;
extern const f64 effect_spark_pitch_span_dp;
extern const f64 effect_spark_pitch_base_dp;
extern f32 effect_neg_zero_f32;
extern EffectPillarVortexMoveFn effect_spell_move_ground_fn;
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern void Vector_Copy(void *dst, void *src);
extern void effect_w33_c_find_spell_target(EffectPillarVortexSpell *spell);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectPillarVortexSpell *spell, s32 param, f32 scale);
extern void menu_spell_clear_extra(EffectPillarVortexSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_burst_emitter_update(EffectPillarVortexSpell *spell);
void effect_pillar_charge_update(EffectPillarVortexSpell *spell);
void effect_pillar_fade_update(EffectPillarVortexSpell *spell);
void effect_radial_spark_burst_update(EffectPillarVortexSpell *spell);
void effect_periodic_spark_emitter_update(EffectPillarVortexSpell *spell);
void effect_floor_vortex_spell_update(EffectPillarVortexSpell *spell);

#endif

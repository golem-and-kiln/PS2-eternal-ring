/* Homing arc seeker, radial ring burst, cluster burst, and eruption spell handlers. */
#ifndef ER_EFFECT_EFFECT_CLUSTER_AND_HOMING_SPELLS_H
#define ER_EFFECT_EFFECT_CLUSTER_AND_HOMING_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectClusterHomingVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectClusterHomingParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectClusterHomingParticleExtra;

typedef struct {
    u16 active;       /* 0x00 */
    u16 spell_id;     /* 0x02 */
    u32 timer;        /* 0x04 */
    void *owner;      /* 0x08 */
    u32 flags;        /* 0x0C */
    s32 max_timer;    /* 0x10 */
    s32 sub_timer;    /* 0x14 */
    s32 state;        /* 0x18 */
    u8 pad_1C[0x08];  /* 0x1C */
    s32 spawn_chance; /* 0x24 */
    u8 pad_28[0x08];  /* 0x28 */
    f32 move_speed;   /* 0x30 */
    u8 pad_34[0x10];  /* 0x34 */
    f32 scale_xz;     /* 0x44 */
    f32 scale_y;      /* 0x48 */
    f32 hit_scale;    /* 0x4C */
    f32 pos[4];       /* 0x50 */
    f32 rot[4];       /* 0x60 */
    s32 kind;         /* 0x70 */
    void *meta;       /* 0x74 */
    s8 active_flag;   /* 0x78 */
    u8 pad_79[0x27];  /* 0x79 */
} __attribute__((aligned(8))) EffectClusterHomingSpell;

typedef void (*EffectClusterBurstFunc)(EffectClusterHomingSpell *spell, f32 *pos);

extern EffectClusterHomingParticleParams effect_particle_params;
extern EffectClusterHomingParticleExtra effect_particle_extra;
extern const EffectClusterHomingVec4 effect_scale_one_vec4;
extern const EffectClusterHomingVec4 effect_color_128_vec4;
extern const EffectClusterHomingVec4 effect_color_warm_gold_vec4;
extern const EffectClusterHomingVec4 effect_vec4_0_1_1_1;
extern EffectClusterBurstFunc effect_cluster_burst_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern void Vector_Copy(void *dst, void *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectClusterHomingSpell *spell, s32 param, f32 scale);
extern EffectClusterHomingSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void ring_emit_jittered_spark_particle(EffectClusterHomingSpell *spell);
extern s32 ring_steer_homing_projectile(EffectClusterHomingSpell *spell);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_act_steer_target(EffectClusterHomingSpell *spell, void *point);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_homing_arc_spell_update(EffectClusterHomingSpell *spell);
void effect_emit_radial_ring_burst(EffectClusterHomingSpell *spell);
void effect_cluster_burst_update(EffectClusterHomingSpell *spell);
void effect_cluster_burst_flash_a(EffectClusterHomingSpell *spell, f32 *pos);
void effect_cluster_burst_sparks_b(EffectClusterHomingSpell *spell, f32 *pos);
void effect_eruption_burst_update(EffectClusterHomingSpell *spell);

#endif

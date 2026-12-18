/* Vortex burst, arcing projectile flight/impact, and delayed sub-spell charge handlers. */
#ifndef ER_EFFECT_EFFECT_ARC_AND_BURST_SPELLS_H
#define ER_EFFECT_EFFECT_ARC_AND_BURST_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectArcBurstVec4;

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
} EffectArcBurstParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectArcBurstParticleExtra;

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
    f32 vel_y;       /* 0x34 */
    f32 scale;       /* 0x38 */
    u8 pad_3C[0x14]; /* 0x3C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x02]; /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) EffectArcBurstSpell;

typedef s32 (*EffectArcBurstMoveFunc)(EffectArcBurstSpell *spell);

extern EffectArcBurstParticleParams effect_particle_params;
extern EffectArcBurstParticleExtra effect_particle_extra;
extern const EffectArcBurstVec4 effect_scale_one_vec4;
extern const EffectArcBurstVec4 effect_color_128_vec4;
extern const EffectArcBurstVec4 effect_color_slate_128_vec4;
extern EffectArcBurstMoveFunc effect_spell_gravity_move_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 effect_camera_spawn_pos[];
extern f32 sin_cos_table[];
extern u32 game_frame_counter;

extern void Sound_StopOrFadeSeSlot(s32 slot_id, s32 mode);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(f32 *dst, f32 *src);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void effect_w29_b_set_spell_faction(EffectArcBurstSpell *spell, s32 param);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_check_spell_hit(EffectArcBurstSpell *spell, s32 param, f32 scale);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);

void effect_vortex_burst_spell_update(EffectArcBurstSpell *spell);
void effect_arc_spell_fly_update(EffectArcBurstSpell *spell);
void effect_arc_spell_impact_update(EffectArcBurstSpell *spell);
void effect_arc_spell_calc_launch(EffectArcBurstSpell *spell);
void effect_delayed_subspell_charge_update(EffectArcBurstSpell *spell);

#endif

/* Palette ring burst, charge orb update, and radial bolt burst spell handlers. */
#ifndef ER_EFFECT_EFFECT_CHARGE_ORB_SPELLS_H
#define ER_EFFECT_EFFECT_CHARGE_ORB_SPELLS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectChargeOrbVec4;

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
} EffectChargeOrbParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectChargeOrbParticleExtra;

typedef struct {
    u16 active;          /* 0x00 */
    u16 spell_id;        /* 0x02 */
    u32 timer;           /* 0x04 */
    void *owner;         /* 0x08 */
    u32 flags;           /* 0x0C */
    s32 palette_index;   /* 0x10 */
    s32 sub_timer;       /* 0x14 */
    s32 state;           /* 0x18 */
    u8 pad_1C[0x14];     /* 0x1C */
    f32 move_speed;      /* 0x30 */
    f32 vel_y;           /* 0x34 */
    f32 scale;           /* 0x38 */
    u8 pad_3C[0x10];     /* 0x3C */
    f32 charge_progress; /* 0x4C */
    f32 pos[4];          /* 0x50 */
    f32 rot[4];          /* 0x60 */
    s32 kind;            /* 0x70 */
    void *meta;          /* 0x74 */
    s8 active_flag;      /* 0x78 */
    u8 pad_79[0x27];     /* 0x79 */
} __attribute__((aligned(8))) EffectChargeOrbSpell;

extern EffectChargeOrbParticleParams effect_particle_params;
extern EffectChargeOrbParticleExtra effect_particle_extra;
extern const EffectChargeOrbVec4 effect_scale_one_vec4;
extern const EffectChargeOrbVec4 effect_color_128_vec4;
extern f32 effect_last_spawn_pos[];
extern u32 game_frame_counter;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void ring_act_set_xy_velocity(void *spell);
extern void ring_calc_orb_pulse_scale(EffectChargeOrbSpell *spell, f32 *out_scale);
extern s32 ring_step_gravity_projectile_hit(EffectChargeOrbSpell *spell);
extern s32 ring_update_twin_bone_arc(EffectChargeOrbSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void effect_palette_ring_burst_a_update(EffectChargeOrbSpell *spell);
void effect_palette_ring_burst_b_update(EffectChargeOrbSpell *spell);
void effect_palette_pulse_burst_update(EffectChargeOrbSpell *spell);
void effect_charge_orb_init(EffectChargeOrbSpell *spell);
void effect_charge_orb_update(EffectChargeOrbSpell *spell);
void effect_charge_bolt_burst_update(EffectChargeOrbSpell *spell);

#endif

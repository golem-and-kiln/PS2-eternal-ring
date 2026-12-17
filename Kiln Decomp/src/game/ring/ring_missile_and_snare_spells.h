/* Ring missile, beam fade, bolt charge, and target-snare spell handlers. */
#ifndef ER_RING_RING_MISSILE_AND_SNARE_SPELLS_H
#define ER_RING_RING_MISSILE_AND_SNARE_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingProjSnareVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 18;
        u32 attr_flag_bit2 : 1;
        u32 pad_19 : 1;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 11;
    } bits;
} RingProjSnareParticleCtrl;

typedef struct {
    s32 life;                       /* 0x00 */
    s32 fade;                       /* 0x04 */
    s32 param_08;                   /* 0x08 */
    s32 param_0C;                   /* 0x0C */
    s32 param_10;                   /* 0x10 */
    s32 param_14;                   /* 0x14 */
    s32 param_18;                   /* 0x18 */
    RingProjSnareParticleCtrl ctrl; /* 0x1C */
} RingProjSnareParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingProjSnareParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 kind_id;       /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    s32 phase_timer;   /* 0x1C */
    void *target;      /* 0x20 */
    void *active_slot; /* 0x24 */
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
    s32 kind;          /* 0x70 */
    s32 damage;        /* 0x74 */
    s8 active_flag;    /* 0x78 */
    u8 pad_79[0x27];   /* 0x79 */
} __attribute__((aligned(8))) RingProjSnareSpell;

typedef void (*RingProjSnareStateFn)(RingProjSnareSpell *spell);

extern f32 effect_last_spawn_pos[];
extern RingProjSnareStateFn effect_spell_state_funcs[];
extern RingProjSnareParticleParams effect_particle_params;
extern RingProjSnareParticleExtra effect_particle_extra;
extern const RingProjSnareVec4 effect_scale_one_vec4;
extern const RingProjSnareVec4 effect_color_128_vec4;
extern const RingProjSnareVec4 effect_scale_three_quarter_vec4;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern s32 effect_check_spell_hit(RingProjSnareSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w29_b_set_active_actor_marks(s32 sfx_id);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);
extern void effect_w45_a_offset_pos_by_rot(RingProjSnareSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(RingProjSnareSpell *spell);
extern void ring_cast_b_emit_charge_ring(RingProjSnareSpell *spell);
extern void ring_cast_k_hide_target(RingProjSnareSpell *spell);
extern void ring_cast_k_release_target(RingProjSnareSpell *spell);
extern void ring_shield_vfx_emit_gyro_rings(RingProjSnareSpell *spell);
extern void ring_spiral_vortex_emit_stacked_rings(RingProjSnareSpell *spell, f32 scale_a, f32 scale_b);
extern void ring_spiral_vortex_emit_outer_column(RingProjSnareSpell *spell, f32 scale_a, f32 scale_b);
extern void ring_bolt_spawn_impact_burst(RingProjSnareSpell *spell);
extern void ring_bolt_spawn_sky_strike(RingProjSnareSpell *spell);
extern void ring_spiral_vortex_emit_lightning_arc(RingProjSnareSpell *spell, f32 scale);
extern void ring_shield_vfx_spawn_sphere_burst(RingProjSnareSpell *spell);
extern void ring_spiral_vortex_spawn_detonate_flash(RingProjSnareSpell *spell);
extern void ring_bolt_spawn_triple_flash(RingProjSnareSpell *spell);
extern void ring_spiral_vortex_spawn_core_pillar(RingProjSnareSpell *spell);
extern void ring_w50_g_update_orbit_pos(RingProjSnareSpell *spell, s32 step);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_missile_spell_init(RingProjSnareSpell *spell);
void ring_missile_charge_state(RingProjSnareSpell *spell);
void ring_missile_fly_state(RingProjSnareSpell *spell);
void ring_beam_fade_state(RingProjSnareSpell *spell);
void ring_bolt_spell_init(RingProjSnareSpell *spell);
void ring_bolt_charge_state(RingProjSnareSpell *spell);
void ring_snare_charge_state(RingProjSnareSpell *spell);
void ring_snare_burst_state(RingProjSnareSpell *spell);

#endif

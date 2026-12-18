/* Ring homing steering, gravity impact checks, helix orbit helpers, and spark/burst emitters. */
#ifndef ER_RING_RING_HOMING_AND_HELIX_HELPERS_H
#define ER_RING_RING_HOMING_AND_HELIX_HELPERS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingHomingHelixVec4;

typedef struct {
    s32 low;
    s32 high;
} RingHomingHelixParticleTag;

typedef union {
    u32 raw;
    u8 bytes[4];
} RingHomingHelixParticleCtrl;

typedef struct {
    RingHomingHelixParticleTag tag;   /* 0x00 */
    s32 life;                         /* 0x08 */
    s32 fade;                         /* 0x0C */
    s32 param_10;                     /* 0x10 */
    s32 param_14;                     /* 0x14 */
    s32 param_18;                     /* 0x18 */
    RingHomingHelixParticleCtrl ctrl; /* 0x1C */
} RingHomingHelixParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingHomingHelixParticleExtra;

typedef struct {
    u8 pad_00[0x50];     /* 0x00 */
    f32 world_mat[4][4]; /* 0x50 */
    f32 pos[4];          /* 0x90 */
    f32 rot[4];          /* 0xA0 */
    f32 scale[4];        /* 0xB0 */
} RingHomingHelixOwnerActor;

typedef struct {
    RingHomingHelixOwnerActor *actor; /* 0x00 */
    u8 pad_04[0x56];                  /* 0x04 */
    u8 flags;                         /* 0x5A */
} RingHomingHelixOwnerSlot;

typedef struct {
    u16 active;                       /* 0x00 */
    u16 kind_id;                      /* 0x02 */
    u32 timer;                        /* 0x04 */
    RingHomingHelixOwnerSlot *owner;  /* 0x08 */
    u32 flags;                        /* 0x0C */
    s32 max_timer;                    /* 0x10 */
    s32 sub_timer;                    /* 0x14 */
    s32 state;                        /* 0x18 */
    s32 phase_timer;                  /* 0x1C */
    void *target_actor;               /* 0x20 */
    void *active_slot;                /* 0x24 */
    s32 step_limit;                   /* 0x28 */
    u32 pad_2C;                       /* 0x2C */
    f32 speed;                        /* 0x30 */
    f32 target_pos[3];                /* 0x34 */
    f32 bolt_radius;                  /* 0x40 */
    f32 orbit_phase_a;                /* 0x44 */
    union {
        f32 orbit_phase_b;
        f32 radius_scale;
    } orbit;                          /* 0x48 */
    f32 hit_scale;                    /* 0x4C */
    f32 pos[4];                       /* 0x50 */
    f32 rot[4];                       /* 0x60 */
    s32 kind;                         /* 0x70 */
    s32 damage;                       /* 0x74 */
    s8 active_flag;                   /* 0x78 */
    u8 pad_79[0x27];                  /* 0x79 */
} __attribute__((aligned(8))) RingHomingHelixSpell;

typedef s32 (*RingHomingHelixMoveFunc)(RingHomingHelixSpell *spell);

extern RingHomingHelixParticleParams effect_particle_params;
extern RingHomingHelixParticleExtra effect_particle_extra;
extern RingHomingHelixMoveFunc effect_spell_gravity_move_funcs[];
extern f32 effect_last_spawn_pos[];
extern f32 sin_cos_table[];
extern const RingHomingHelixVec4 effect_scale_one_vec4;
extern const RingHomingHelixVec4 effect_color_128_vec4;
extern const RingHomingHelixVec4 effect_vec4_0_1_1_1;
extern const RingHomingHelixVec4 effect_color_gold_128_vec4;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern RingHomingHelixSpell *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void gfx_find_bone_marker_pos(RingHomingHelixOwnerActor *actor, s32 bone_idx, f32 *out_pos);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);
extern s32 effect_check_spell_hit(RingHomingHelixSpell *spell, s32 param, f32 scale);

void ring_calc_orb_pulse_scale(RingHomingHelixSpell *spell, f32 *out_scale);
s32 ring_step_gravity_projectile_hit(RingHomingHelixSpell *spell);
s32 ring_update_twin_bone_arc(RingHomingHelixSpell *spell);
void ring_emit_jittered_spark_particle(RingHomingHelixSpell *spell);
s32 ring_steer_homing_projectile(RingHomingHelixSpell *spell);
void ring_helix_compute_orbit_points(RingHomingHelixSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius);
void ring_helix_spawn_arc_segment(RingHomingHelixSpell *spell, f32 *pos_a, f32 *pos_b);
void ring_emit_helix_burst_particles(RingHomingHelixSpell *spell);

#endif

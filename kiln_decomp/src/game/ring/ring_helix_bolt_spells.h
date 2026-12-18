/* Twin-helix bolt spell initializer and seek, converge, and burst state handlers. */
#ifndef ER_RING_RING_HELIX_BOLT_SPELLS_H
#define ER_RING_RING_HELIX_BOLT_SPELLS_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingHelixVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingHelixParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingHelixParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
    u8 pad_A0[0x78]; /* 0x0A0 */
    f32 height;      /* 0x118 */
} RingHelixTargetActor;

typedef struct {
    RingHelixTargetActor *actor; /* 0x000 */
    u8 pad_04[0x60];             /* 0x004 */
    s16 health;                  /* 0x064 */
    u16 hit_accum_a;             /* 0x066 */
    u16 hit_accum_b;             /* 0x068 */
    u8 pad_6A[0x116];            /* 0x06A */
} RingHelixTargetSlot;

typedef struct {
    u16 active;                        /* 0x00 */
    u16 kind_id;                       /* 0x02 */
    u32 timer;                         /* 0x04 */
    void *owner;                       /* 0x08 */
    u32 flags;                         /* 0x0C */
    s32 max_timer;                     /* 0x10 */
    s32 sub_timer;                     /* 0x14 */
    s32 state;                         /* 0x18 */
    s32 phase_timer;                   /* 0x1C */
    RingHelixTargetSlot *target_actor; /* 0x20 */
    u8 pad_24[0x1C];                   /* 0x24 */
    f32 bolt_radius;                   /* 0x40 */
    f32 orbit_phase_a;                 /* 0x44 */
    f32 orbit_phase_b;                 /* 0x48 */
    u32 pad_4C;                        /* 0x4C */
    f32 pos[4];                        /* 0x50 */
    f32 rot[4];                        /* 0x60 */
    s32 kind;                          /* 0x70 */
    s32 damage;                        /* 0x74 */
    s8 active_flag;                    /* 0x78 */
    u8 pad_79[0x27];                   /* 0x79 */
} __attribute__((aligned(8))) RingHelixSpell;

typedef void (*RingHelixStateFunc)(RingHelixSpell *spell);

extern RingHelixParticleParams effect_particle_params;
extern RingHelixParticleExtra effect_particle_extra;
extern RingHelixStateFunc effect_spell_state_funcs[];
extern f32 effect_last_spawn_pos[];
extern const RingHelixVec4 effect_scale_one_vec4;
extern const RingHelixVec4 effect_color_128_vec4;
extern const f64 ring_helix_neg_half_pi_dp;
extern const f64 ring_helix_three_quarter_pi_dp;
extern const f64 ring_helix_neg_quarter_pi_dp;

extern void Vector_Copy(void *dst, void *src);
extern s32 effect_check_spell_hit(RingHelixSpell *spell, s32 param, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_w29_b_max_actor_mark(RingHelixTargetSlot *target, s32 sfx_id);
extern s32 effect_w33_c_follow_target_center(RingHelixSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(RingHelixSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(RingHelixSpell *spell);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 ring_cast_a_check_target_timeout(RingHelixSpell *spell);
extern s32 ring_cast_a_probe_max_height(RingHelixSpell *spell, f32 *out_max);
extern void ring_cast_a_spawn_random_bolt(RingHelixSpell *spell, f32 radius);
extern void ring_helix_bolt_compute_orbit_points(RingHelixSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius);
extern void ring_helix_emit_flare_pair(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha);
extern void ring_helix_bolt_spawn_arc_segment(RingHelixSpell *spell, f32 *pos_a, f32 *pos_b);
extern void ring_w37_g_spawn_floor_ripple(RingHelixSpell *spell);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_helix_bolt_init(RingHelixSpell *spell);
void ring_helix_bolt_seek_state(RingHelixSpell *spell);
void ring_helix_bolt_converge_state(RingHelixSpell *spell);
void ring_helix_bolt_burst_state(RingHelixSpell *spell);

#endif

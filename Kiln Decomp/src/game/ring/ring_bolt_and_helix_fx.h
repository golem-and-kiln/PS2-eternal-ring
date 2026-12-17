/* Sky-bolt impact burst VFX and twin-helix orbit, arc, and flare emitters. */
#ifndef ER_RING_RING_BOLT_AND_HELIX_FX_H
#define ER_RING_RING_BOLT_AND_HELIX_FX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingBoltHelixVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 18;
        u32 attr_flag_bit2 : 1;
        u32 pad_19 : 7;
        u32 ctrl_hi_bit2 : 1;
        u32 ctrl_hi_bit3 : 1;
        u32 pad_28 : 4;
    } bits;
} RingBoltHelixParticleCtrl;

typedef struct {
    s32 life;                       /* 0x00 */
    s32 fade;                       /* 0x04 */
    s32 param_08;                   /* 0x08 */
    s32 param_0C;                   /* 0x0C */
    s32 param_10;                   /* 0x10 */
    s32 param_14;                   /* 0x14 */
    s32 param_18;                   /* 0x18 */
    RingBoltHelixParticleCtrl ctrl; /* 0x1C */
} RingBoltHelixParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingBoltHelixParticleExtra;

typedef struct {
    u16 active;        /* 0x00 */
    u16 pad_02;        /* 0x02 */
    u32 timer;         /* 0x04 */
    void *owner;       /* 0x08 */
    u32 flags;         /* 0x0C */
    s32 max_timer;     /* 0x10 */
    s32 sub_timer;     /* 0x14 */
    s32 state;         /* 0x18 */
    s32 phase_timer;   /* 0x1C */
    void *target;      /* 0x20 */
    void *active_slot; /* 0x24 */
    u8 pad_28[0x1C];   /* 0x28 */
    f32 orbit_phase_a; /* 0x44 */
    f32 orbit_phase_b; /* 0x48 */
    u32 pad_4C;        /* 0x4C */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
} __attribute__((aligned(8))) RingBoltHelixSpell;

extern f32 sin_cos_table[];
extern RingBoltHelixParticleParams effect_particle_params;
extern RingBoltHelixParticleExtra effect_particle_extra;
extern const RingBoltHelixVec4 effect_scale_one_vec4;
extern const RingBoltHelixVec4 effect_color_128_vec4;
extern const RingBoltHelixVec4 player_burst_flash_scale_vec4;
extern const RingBoltHelixVec4 player_burst_flash_color_vec4;
extern const RingBoltHelixVec4 ring_bolt_downward_rot_vec4;
extern const f64 ring_helix_flare_a_period_dp;
extern const f64 ring_helix_flare_a_half_dp;
extern const f64 ring_helix_flare_b_period_dp;
extern const f64 ring_helix_flare_b_half_dp;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void ring_bolt_spawn_triple_flash(RingBoltHelixSpell *spell);
void ring_bolt_spawn_impact_burst(RingBoltHelixSpell *spell);
void ring_bolt_spawn_sky_strike(RingBoltHelixSpell *spell);
void ring_helix_bolt_compute_orbit_points(RingBoltHelixSpell *spell, f32 *out_pos_a, f32 *out_pos_b, f32 radius);
void ring_helix_bolt_spawn_arc_segment(RingBoltHelixSpell *spell, f32 *pos_a, f32 *pos_b);
void ring_helix_spawn_scaled_arc_segment(RingBoltHelixSpell *spell, f32 *pos_a, f32 *pos_b, f32 radius);
void ring_helix_emit_flare_pair(f32 *pos, f32 *rot, f32 *scale_pair, f32 alpha);

#endif

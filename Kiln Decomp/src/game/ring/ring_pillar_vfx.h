/* Ring and pillar spell particle emitter, sky beam, and homing bolt helpers. */
#ifndef ER_RING_RING_PILLAR_VFX_H
#define ER_RING_RING_PILLAR_VFX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vec_math.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingPillarVfxVec4;

typedef union {
    u32 raw;
    struct {
        u32 pad_0 : 20;
        u32 attr_flag_bit4 : 1;
        u32 pad_21 : 10;
        u32 ctrl_hi_sign : 1;
    } bits;
} RingPillarVfxParticleCtrl;

typedef struct {
    s32 life;                       /* 0x00 */
    s32 fade;                       /* 0x04 */
    s32 param_08;                   /* 0x08 */
    s32 param_0C;                   /* 0x0C */
    s32 param_10;                   /* 0x10 */
    s32 param_14;                   /* 0x14 */
    s32 param_18;                   /* 0x18 */
    RingPillarVfxParticleCtrl ctrl; /* 0x1C */
} RingPillarVfxParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingPillarVfxParticleExtra;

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
    u8 pad_28[0x28];   /* 0x28 */
    f32 pos[4];        /* 0x50 */
    f32 rot[4];        /* 0x60 */
} __attribute__((aligned(8))) RingPillarVfxSpell;

extern f32 sin_cos_table[];
extern RingPillarVfxParticleParams effect_particle_params;
extern RingPillarVfxParticleExtra effect_particle_extra;
extern const RingPillarVfxVec4 effect_color_128_vec4;
extern const RingPillarVfxVec4 effect_scale_one_vec4;
extern const RingPillarVfxVec4 player_spell_scale_vec4;
extern const RingPillarVfxVec4 map_sky_burst_scale_vec4;
extern const RingPillarVfxVec4 ring_pillar_scale_eight_vec4;
extern const RingPillarVfxVec4 ring_pillar_burst_color_vec4;
extern const RingPillarVfxVec4 ring_pillar_neg_half_pi_rot_vec4;
extern const RingPillarVfxVec4 ring_pillar_scale_one_half_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern s32 ring_cast_h_snap_pos_to_ground_a(f32 *pos);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_pillar_vfx_emit_aura_column(RingPillarVfxSpell *spell, s32 step, f32 color_scale);
void ring_pillar_vfx_spawn_impact_burst(f32 *pos);
void ring_pillar_vfx_spawn_radial_sparks(f32 *pos);
void ring_pillar_vfx_emit_sky_beam(f32 *pos, s32 step, f32 color_scale);
void ring_pillar_vfx_spawn_homing_bolt(RingPillarVfxSpell *spell, s32 angle_offset);
void ring_pillar_vfx_emit_spin_ring(RingPillarVfxSpell *spell, f32 scale_factor, f32 color_scale);
void ring_pillar_vfx_spawn_ground_core(RingPillarVfxSpell *spell);

#endif

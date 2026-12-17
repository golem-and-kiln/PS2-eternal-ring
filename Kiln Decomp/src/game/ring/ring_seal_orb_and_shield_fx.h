/* Ring seal orb, floor wave, crescent wake, and green gyro shield VFX helpers. */
#ifndef ER_RING_RING_SEAL_ORB_AND_SHIELD_FX_H
#define ER_RING_RING_SEAL_ORB_AND_SHIELD_FX_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vec_math.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingSealOrbVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingSealOrbParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingSealOrbParticleExtra;

typedef struct {
    u32 pad_00; /* 0x00 */
    f32 radius; /* 0x04 */
} RingSealOrbTargetMeta;

typedef struct {
    u16 active;                  /* 0x00 */
    u16 pad_02;                  /* 0x02 */
    u8 pad_04[0x4C];             /* 0x04 */
    f32 pos[4];                  /* 0x50 */
    u8 pad_60[0x14];             /* 0x60 */
    RingSealOrbTargetMeta *meta; /* 0x74 */
    u8 pad_78[0x28];             /* 0x78 */
} __attribute__((aligned(8))) RingSealOrbTarget;

typedef struct {
    u16 active;                  /* 0x00 */
    u16 pad_02;                  /* 0x02 */
    u32 timer;                   /* 0x04 */
    void *owner;                 /* 0x08 */
    u32 flags;                   /* 0x0C */
    s32 max_timer;               /* 0x10 */
    s32 sub_timer;               /* 0x14 */
    s32 state;                   /* 0x18 */
    s32 phase_timer;             /* 0x1C */
    RingSealOrbTarget *target;   /* 0x20 */
    void *active_slot;           /* 0x24 */
    u8 pad_28[0x14];             /* 0x28 */
    f32 radius;                  /* 0x3C */
    u8 pad_40[0x10];             /* 0x40 */
    f32 pos[4];                  /* 0x50 */
    f32 rot[4];                  /* 0x60 */
    s32 kind;                    /* 0x70 */
    RingSealOrbTargetMeta *meta; /* 0x74 */
    u8 pad_78[0x28];             /* 0x78 */
} __attribute__((aligned(8))) RingSealOrbSpell;

extern f32 sin_cos_table[];
extern sceVu0FMATRIX identity_matrix;
extern f32 effect_last_spawn_pos[];
extern RingSealOrbParticleParams effect_particle_params;
extern RingSealOrbParticleExtra effect_particle_extra;
extern const RingSealOrbVec4 effect_scale_one_vec4;
extern const RingSealOrbVec4 effect_scale_half_vec4;
extern const RingSealOrbVec4 effect_color_128_vec4;
extern RingSealOrbVec4 ring_shield_green_color_vec4;
extern const RingSealOrbVec4 ring_slash_trail_color_vec4;
extern const RingSealOrbVec4 ring_orb_glow_color_vec4;
extern const s32 ring_bind_orb_particle_ids[4];
extern const s32 ring_seal_orb_particle_ids[4];
extern const s32 ring_seal_orb_palette_indices[4];

extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void player_spell_rotate_dir_a(f32 *vec, f32 angle);
extern void player_spell_rotate_dir_b(f32 *vec, f32 angle);
extern void player_spell_emit_beam_arc(f32 *pos_a, f32 *pos_b);
extern s32 effect_check_target_in_view(RingSealOrbTarget *target, f32 *out_dist);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void ring_seal_spawn_floor_wave(RingSealOrbSpell *spell);
void ring_slash_emit_crescent_wake(RingSealOrbSpell *spell);
void ring_shield_emit_green_gyro_rings(RingSealOrbSpell *spell);
void ring_bind_emit_orb_quartet(RingSealOrbSpell *spell);
s32 ring_seal_check_target_hit(RingSealOrbSpell *spell);
void ring_seal_emit_linked_orbs(RingSealOrbSpell *spell);

#endif

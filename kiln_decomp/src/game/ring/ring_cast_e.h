/* Ring spell cast/orbit effect and target-detonation helpers. */
#ifndef ER_RING_RING_CAST_E_H
#define ER_RING_RING_CAST_E_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingCastEVec4;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 position[4]; /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0x64]; /* 0x0B0 */
    f32 scale_base;  /* 0x114 */
    f32 scale_alt;   /* 0x118 */
} RingCastEActor;

typedef struct {
    RingCastEActor *actor; /* 0x00 */
    u8 pad_04[0x56];       /* 0x04 */
    u8 flags;              /* 0x5A */
} RingCastEOwner;

typedef struct {
    u8 pad_00[0x2D]; /* 0x00 */
    u8 mp_cost;      /* 0x2D */
} RingCastEMeta;

typedef struct {
    u16 active;          /* 0x00 */
    u16 pad_02;          /* 0x02 */
    u8 pad_04[0x4C];     /* 0x04 */
    f32 pos[4];          /* 0x50 */
    f32 rot[4];          /* 0x60 */
    u8 pad_70[0x04];     /* 0x70 */
    RingCastEMeta *meta; /* 0x74 */
} RingCastETargetSpell;

typedef struct {
    RingCastEActor *actor; /* 0x00 */
    u8 pad_04[0x4C];       /* 0x04 */
    f32 pos[4];            /* 0x50 */
    f32 rot[4];            /* 0x60 */
} RingCastETarget;

typedef struct {
    u16 active;            /* 0x00 */
    u16 pad_02;            /* 0x02 */
    u32 timer;             /* 0x04 */
    RingCastEOwner *owner; /* 0x08 */
    u32 flags;             /* 0x0C */
    u8 pad_10[0x10];       /* 0x10 */
    void *target;          /* 0x20 */
    u8 pad_24[0x2C];       /* 0x24 */
    f32 pos[4];            /* 0x50 */
    f32 rot[4];            /* 0x60 */
    s32 kind;              /* 0x70 */
} RingCastESpell;

typedef union {
    u64 raw;
    struct {
        s32 low;
        s32 high;
    } words;
} RingCastEParticleTag;

typedef struct {
    RingCastEParticleTag tag; /* 0x00 */
    s32 life;                 /* 0x08 */
    s32 fade;                 /* 0x0C */
    s32 param_10;             /* 0x10 */
    s32 param_14;             /* 0x14 */
    s32 param_18;             /* 0x18 */
    u32 ctrl;                 /* 0x1C */
} RingCastEParticleParams;

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern f32 player_eye_height_offset[];
extern RingCastEParticleParams effect_particle_params;
extern RingCastEVec4 map_spell_trail_palette[];
extern const RingCastEVec4 effect_scale_one_vec4;
extern const RingCastEVec4 effect_color_128_vec4;
extern const RingCastEVec4 ring_pillar_scale_eight_vec4;
extern u32 game_frame_counter;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void item_calc_aim_angles(f32 *target_pos, f32 *src_pos, f32 *out_yaw, f32 *out_pitch);
extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern void *effect_w29_b_spawn_spell(s32 effect_id, f32 *pos, f32 *rot, s32 param_a, s32 param_b);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void player_add_mp(s32 amount);

void ring_cast_e_snap_ground_pos(RingCastESpell *spell, f32 *pos);
s32 ring_cast_e_check_ground_hit(RingCastESpell *spell);
f32 ring_cast_e_get_target_scale(RingCastESpell *spell);
void ring_cast_e_emit_core_glow(RingCastESpell *spell);
void ring_cast_e_orbit_follow_a(RingCastESpell *spell, s32 mode);
void ring_cast_e_detonate_target(RingCastESpell *spell);
void ring_cast_e_orbit_follow_b(RingCastESpell *spell, s32 mode);
void ring_cast_e_emit_ring_wave(RingCastESpell *spell, s32 angle);

#endif

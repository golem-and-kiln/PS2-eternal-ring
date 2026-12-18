/* Ring cast ground snapping, front-offset, spark, and charge orb helpers. */
#ifndef ER_RING_RING_CAST_C_H
#define ER_RING_RING_CAST_C_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingCastCVec4;

typedef struct {
    u32 pad_0 : 20;
    u32 attr_flag_bit4 : 1;
} RingCastCParticleFlags;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingCastCParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingCastCParticleExtra;

typedef struct {
    u16 active;                    /* 0x00 */
    u16 pad_02;                    /* 0x02 */
    u32 timer;                     /* 0x04 */
    void *owner;                   /* 0x08 */
    u32 flags;                     /* 0x0C */
    s32 max_timer;                 /* 0x10 */
    s32 sub_timer;                 /* 0x14 */
    s32 state;                     /* 0x18 */
    s32 phase_timer;               /* 0x1C */
    ActiveActorSlot *target_actor; /* 0x20 */
    void *active_slot;             /* 0x24 */
    u8 pad_28[0x28];               /* 0x28 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
} __attribute__((aligned(8))) RingCastCSpell;

extern f32 sin_cos_table[];
extern f32 player_eye_height_offset[];
extern RingCastCParticleParams effect_particle_params;
extern RingCastCParticleExtra effect_particle_extra;
extern const RingCastCVec4 effect_scale_one_vec4;
extern const RingCastCVec4 effect_color_128_vec4;
extern const RingCastCVec4 ring_glow_half_pi_rot_vec4;
extern const RingCastCVec4 ring_charge_orb_scale_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

s32 ring_cast_c_snap_target_to_ground(RingCastCSpell *spell);
s32 ring_cast_c_snap_pos_to_ground(f32 *pos);
void ring_cast_c_calc_front_pos(RingCastCSpell *spell, f32 *out_pos);
void ring_cast_c_spawn_random_spark(f32 *pos);
void ring_cast_c_spawn_charge_orb(RingCastCSpell *spell, f32 scale);
s32 ring_cast_c_snap_target_floor(RingCastCSpell *spell, f32 dist);
void ring_cast_c_snap_pos_floor(f32 *pos);

#endif

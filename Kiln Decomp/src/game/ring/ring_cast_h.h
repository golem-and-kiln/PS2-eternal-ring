/* Ring cast target ground snapping, glow, ring, and orb effect helpers. */
#ifndef ER_RING_RING_CAST_H_H
#define ER_RING_RING_CAST_H_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingCastHVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingCastHParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingCastHParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 position[4]; /* 0x090 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0x64]; /* 0x0B0 */
    f32 scale_base;  /* 0x114 */
    f32 scale_alt;   /* 0x118 */
} RingCastHActor;

typedef struct {
    RingCastHActor *actor; /* 0x00 */
} RingCastHTargetSlot;

typedef struct {
    u16 active;                        /* 0x00 */
    u16 pad_02;                        /* 0x02 */
    u32 timer;                         /* 0x04 */
    void *owner;                       /* 0x08 */
    u32 flags;                         /* 0x0C */
    s32 max_timer;                     /* 0x10 */
    s32 sub_timer;                     /* 0x14 */
    s32 state;                         /* 0x18 */
    s32 phase_timer;                   /* 0x1C */
    RingCastHTargetSlot *target_actor; /* 0x20 */
    void *active_slot;                 /* 0x24 */
    u8 pad_28[0x28];                   /* 0x28 */
    f32 pos[4];                        /* 0x50 */
    f32 rot[4];                        /* 0x60 */
} __attribute__((aligned(8))) RingCastHSpell;

extern f32 player_eye_height_offset[];
extern RingCastHParticleParams effect_particle_params;
extern RingCastHParticleExtra effect_particle_extra;
extern const RingCastHVec4 effect_color_128_vec4;
extern const RingCastHVec4 player_burst_flash_scale_vec4;
extern const RingCastHVec4 player_burst_flash_color_vec4;
extern const RingCastHVec4 ring_glow_half_pi_rot_vec4;
extern const RingCastHVec4 ring_glow_scale_three_vec4;
extern const RingCastHVec4 ring_vortex_core_scale_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

s32 ring_cast_h_init_target_pos_a(RingCastHSpell *spell);
s32 ring_cast_h_snap_pos_to_ground_a(f32 *pos);
void ring_cast_h_spawn_glow_a(RingCastHSpell *spell, f32 color_scale);
s32 ring_cast_h_init_target_pos_b(RingCastHSpell *spell);
void ring_cast_h_snap_pos_to_ground_b(f32 *pos);
void ring_cast_h_spawn_rings_a(RingCastHSpell *spell);
void ring_cast_h_spawn_orb_a(RingCastHSpell *spell, f32 *color);

#endif

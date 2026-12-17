/* Ring cast visual particle, ground snap, and burst helpers. */
#ifndef ER_RING_RING_CAST_D_H
#define ER_RING_RING_CAST_D_H

#include "common.h"
#include <libvu0.h>
#include "core/game.h"
#include "math/vu0.h"
#include "math/vec_math.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingCastDVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingCastDParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingCastDParticleExtra;

typedef struct {
    u8 pad_00[0x20];               /* 0x00 */
    ActiveActorSlot *target_actor; /* 0x20 */
    u8 pad_24[0x2C];               /* 0x24 */
    f32 pos[4];                    /* 0x50 */
    f32 rot[4];                    /* 0x60 */
} __attribute__((aligned(8))) RingCastDSpell;

extern f32 sin_cos_table[];
extern f32 player_eye_height_offset[];
extern RingCastDParticleParams effect_particle_params;
extern RingCastDParticleExtra effect_particle_extra;
extern const RingCastDVec4 effect_scale_one_vec4;
extern const RingCastDVec4 effect_color_128_vec4;
extern const RingCastDVec4 effect_color_255_128_vec4;
extern const RingCastDVec4 ring_pillar_scale_eight_vec4;
extern const RingCastDVec4 player_burst_flash_scale_vec4;
extern const RingCastDVec4 player_burst_flash_color_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_w29_b_check_floor(f32 *pos, s32 *out_hit);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void ring_cast_d_spawn_ripple_rings(f32 *pos);
void ring_cast_d_spawn_shockwave_rings(f32 *pos);
s32 ring_cast_d_init_target_ground_pos(RingCastDSpell *spell);
void ring_cast_d_snap_pos_to_ground(f32 *pos);
void ring_cast_d_spawn_swirl_particle(RingCastDSpell *spell, f32 radius);
void ring_cast_d_spawn_pillar_burst(RingCastDSpell *spell);
void ring_cast_d_spawn_aura_pulse(RingCastDSpell *spell, f32 scale_factor);

#endif

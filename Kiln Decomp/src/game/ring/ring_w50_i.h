/* Ring spell cast flash effect spawner. */
#ifndef ER_RING_RING_W50_I_H
#define ER_RING_RING_W50_I_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingW50IVec4;

typedef struct {
    u32 pad_0 : 20;
    u32 attr_flag_bit4 : 1;
} RingW50IParticleFlags;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingW50IParticleParams;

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
} __attribute__((aligned(8))) RingW50ISpell;

extern RingW50IParticleParams effect_particle_params;
extern const RingW50IVec4 effect_color_128_vec4;
extern const RingW50IVec4 player_pillar_scale_two_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void ring_w50_i_spawn_cast_flash(RingW50ISpell *spell);

#endif

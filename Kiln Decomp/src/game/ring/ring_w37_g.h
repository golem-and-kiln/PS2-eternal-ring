/* Ring spell floor ripple particle emitter. */
#ifndef ER_RING_RING_W37_G_H
#define ER_RING_RING_W37_G_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} RingW37GVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} RingW37GParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} RingW37GParticleExtra;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    f32 pos[4];      /* 0x50 */
} __attribute__((aligned(8))) RingW37GSpell;

extern RingW37GParticleParams effect_particle_params;
extern RingW37GParticleExtra effect_particle_extra;
extern const RingW37GVec4 effect_scale_one_vec4;
extern const RingW37GVec4 effect_color_128_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *rot, void *scale, void *color);
extern void effect_w46_e_scale_vectors_by_life(RingW37GSpell *spell, f32 *scale, f32 *color, f32 floor_y);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void ring_w37_g_spawn_floor_ripple(RingW37GSpell *spell);

#endif

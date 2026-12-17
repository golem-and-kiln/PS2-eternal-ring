/* Player spell floor ring particle emitter. */
#ifndef ER_PLAYER_PLAYER_W37_H_H
#define ER_PLAYER_PLAYER_W37_H_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW37HVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerW37HParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerW37HParticleExtra;

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    u8 *meta;        /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) PlayerW37HSpell;

extern PlayerW37HParticleParams effect_particle_params;
extern PlayerW37HParticleExtra effect_particle_extra;
extern const PlayerW37HVec4 effect_scale_one_vec4;
extern const PlayerW37HVec4 effect_color_128_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *rot, void *scale, void *color);
extern void effect_w46_e_scale_vectors_by_life(PlayerW37HSpell *spell, f32 *scale, f32 *color, f32 floor_y);
extern s32 effect_w29_b_check_floor(f32 *pos, f32 *out_y);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void player_w37_h_emit_floor_ring(PlayerW37HSpell *spell);

#endif

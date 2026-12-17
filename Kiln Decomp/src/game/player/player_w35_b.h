/* Player scatter spark particle burst and target-snap positioning helpers. */
#ifndef ER_PLAYER_PLAYER_W35_B_H
#define ER_PLAYER_PLAYER_W35_B_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW35BVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerW35BParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerW35BParticleExtra;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} PlayerW35BActor;

typedef struct {
    PlayerW35BActor *actor; /* 0x00 */
    u8 pad_04[0x60];        /* 0x04 */
    s16 cur_hp;             /* 0x64 */
} PlayerW35BTarget;

typedef struct {
    u8 pad_00[0x20];          /* 0x00 */
    PlayerW35BTarget *target; /* 0x20 */
    u8 pad_24[0x1C];          /* 0x24 */
    f32 offset[4];            /* 0x40 */
    f32 pos[4];               /* 0x50 */
} __attribute__((aligned(8))) PlayerW35BSpell;

extern PlayerW35BParticleParams effect_particle_params;
extern PlayerW35BParticleExtra effect_particle_extra;
extern const PlayerW35BVec4 effect_color_128_vec4;
extern const PlayerW35BVec4 player_pillar_scale_two_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void player_w35_b_emit_scatter_spark(PlayerW35BSpell *spell);
s32 player_w35_b_snap_to_target(PlayerW35BSpell *spell);

#endif

/* Player spell beam hit particle emitter (0x001A26E8 - 0x001A281F). */
#ifndef ER_PLAYER_PLAYER_W40_D_H
#define ER_PLAYER_PLAYER_W40_D_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW40DVec4;

typedef struct {
    u8 pad_00[0x1F];
    u8 flags_hi;
} PlayerW40DParticleCtrlBytes;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} PlayerW40DParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} PlayerW40DParticleExtra;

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
} __attribute__((aligned(8))) PlayerW40DSpell;

extern PlayerW40DParticleParams effect_particle_params;
extern PlayerW40DParticleExtra effect_particle_extra;
extern const PlayerW40DVec4 effect_scale_one_vec4;
extern const PlayerW40DVec4 effect_color_128_vec4;

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *rot, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void player_w40_d_emit_beam_hit(PlayerW40DSpell *spell, f32 *pos, f32 *target_pos);

#endif

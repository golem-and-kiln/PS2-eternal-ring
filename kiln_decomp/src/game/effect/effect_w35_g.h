/* Spell flare end and camera flash effect helpers. */
#ifndef ER_EFFECT_EFFECT_W35_G_H
#define ER_EFFECT_EFFECT_W35_G_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectW35GVec4;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EffectW35GCamera;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectW35GParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectW35GParticleExtra;

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u32 timer;       /* 0x04 */
    u8 pad_08[0x58]; /* 0x08 */
    f32 rot[4];      /* 0x60 */
    u8 pad_70[0x08]; /* 0x70 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} __attribute__((aligned(8))) EffectW35GSpell;

extern f32 sin_cos_table[];
extern EffectW35GCamera game_camera;
extern EffectW35GParticleParams effect_particle_params;
extern EffectW35GParticleExtra effect_particle_extra;
extern const EffectW35GVec4 effect_scale_one_vec4;
extern const EffectW35GVec4 effect_color_128_vec4;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void effect_w35_g_flare_end(EffectW35GSpell *spell);
void effect_w35_g_camera_flash_init(EffectW35GSpell *spell);
void effect_w35_g_flash_end(EffectW35GSpell *spell);

#endif

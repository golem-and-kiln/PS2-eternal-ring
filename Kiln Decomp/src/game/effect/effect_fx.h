/* Matched particle and effect primitives: sprite expand, glow, orient, arc, ember, and snap. */
#ifndef ER_EFFECT_EFFECT_FX_H
#define ER_EFFECT_EFFECT_FX_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectFxVec4;

typedef struct {
    s32 tag_low;  /* 0x00 */
    s32 tag_high; /* 0x04 */
    s32 life;     /* 0x08 */
    s32 fade;     /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectFxParticleParams;

typedef struct {
    u8 pad_00[2];      /* 0x00 */
    u8 active;         /* 0x02 */
    u8 flags;          /* 0x03 */
    u8 pad_04[8];      /* 0x04 */
    u32 timer;         /* 0x0C */
    f32 pos[4];        /* 0x10 */
    f32 rot[4];        /* 0x20 */
    f32 scale[4];      /* 0x30 */
    f32 color[4];      /* 0x40 */
    s32 duration;      /* 0x50 */
    s32 hold_len;      /* 0x54 */
    s32 variant;       /* 0x58 */
    s32 fade_start;    /* 0x5C */
    s32 step_count;    /* 0x60 */
    s32 step_inc;      /* 0x64 */
    s32 base_x;        /* 0x68 */
    union {
        u32 flags;
        struct {
            u8 pad[3];
            u8 mode;
        } bytes;
    } sub;             /* 0x6C */
    f32 speed;         /* 0x70 */
    f32 vel[3];        /* 0x74 */
    f32 drag;          /* 0x80 */
    f32 color_step[3]; /* 0x84 */
} EffectFx;

extern f32 sin_cos_table[];
extern f32 game_camera[];
extern EffectFxParticleParams effect_particle_params;
extern s32 mapobj_burst_effect_ids[4][4];
extern const EffectFxVec4 effect_arc_trail_default_color;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern s32 effect_arc_jitter_steer(EffectFx *effect, f32 *pos, f32 *rot);
extern void item_w44_c_copy_block64(s32 *params, EffectFxParticleParams *dst);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void effect_fx_sprite_expand_update(EffectFx *effect);
void effect_fx_glow_b_init(EffectFx *effect);
void effect_fx_orient_from_vel(EffectFx *effect);
void effect_fx_arc_update(EffectFx *effect);
void effect_fx_float_ember_init(EffectFx *effect);
void effect_fx_noop_a(void);
void effect_fx_noop_b(void);
void effect_fx_noop_c(void);
void effect_fx_noop_d(void);
void effect_fx_snap_behind_player(EffectFx *effect);

#endif

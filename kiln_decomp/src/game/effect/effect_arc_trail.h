/* Wind-drift fade, branching arc/lightning trail, and pulse burst effect handlers. */
#ifndef ER_EFFECT_EFFECT_ARC_TRAIL_H
#define ER_EFFECT_EFFECT_ARC_TRAIL_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} EffectArcTrailVec4;

typedef struct {
    s32 life;     /* 0x00 */
    s32 fade;     /* 0x04 */
    s32 param_08; /* 0x08 */
    s32 param_0C; /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} EffectArcTrailParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 pos[3];   /* 0x04 */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} EffectArcTrailParticleExtra;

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
} EffectArcTrail;

extern f32 sin_cos_table[];
extern s32 mapobj_burst_effect_ids[4][4];
extern f32 mapobj_effect_drift_wind_vel[4];
extern EffectArcTrailParticleParams effect_particle_params;
extern EffectArcTrailParticleExtra effect_particle_extra;
extern const EffectArcTrailVec4 effect_arc_trail_default_color;
extern const EffectArcTrailVec4 effect_arc_trail_default_scale;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *vel, f32 max_angle);
extern void item_w44_c_copy_block64(void *src, void *dst);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);

void effect_wind_drift_fade_update(EffectArcTrail *effect);
void effect_arc_branch_init(EffectArcTrail *effect);
void effect_arc_branch_update(EffectArcTrail *effect);
void effect_arc_spark_emit(EffectArcTrail *effect);
s32 effect_arc_steer_toward(EffectArcTrail *effect, f32 *target_pos, f32 *rot);
void effect_arc_offset_branch_pos(EffectArcTrail *effect, EffectArcTrailParticleExtra *extra);
void effect_pulse_burst_init(EffectArcTrail *effect);
void effect_pulse_burst_update(EffectArcTrail *effect);

#endif

/* Map object / spell particle action helpers, fade updates, and vortex states. */
#ifndef ER_MAP_OBJECT_MAPOBJ_ACT_A_H
#define ER_MAP_OBJECT_MAPOBJ_ACT_A_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} MapObjActAVec4;

typedef struct {
    s32 tag_low;  /* 0x00 */
    s32 tag_high; /* 0x04 */
    s32 life;     /* 0x08 */
    s32 fade;     /* 0x0C */
    s32 param_10; /* 0x10 */
    s32 param_14; /* 0x14 */
    s32 param_18; /* 0x18 */
    u32 ctrl;     /* 0x1C */
} MapObjActAParticleParams;

typedef struct {
    f32 param_00; /* 0x00 */
    f32 param_04; /* 0x04 */
    f32 param_08; /* 0x08 */
    f32 param_0C; /* 0x0C */
    f32 param_10; /* 0x10 */
    f32 color[3]; /* 0x14 */
} MapObjActAParticleExtra;

typedef struct {
    u8 pad_00[4]; /* 0x00 */
    f32 pos[3];   /* 0x04 */
} MapObjActATarget;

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
} MapObjActAEffect;

typedef void (*MapObjActAStateFn)(MapObjActAEffect *effect);

extern MapObjActAParticleParams effect_particle_params;
extern MapObjActAParticleExtra effect_particle_extra;
extern MapObjActAStateFn mapobj_vortex_state_funcs[];
extern const MapObjActAVec4 effect_arc_trail_default_scale;

extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);
extern void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *vel, f32 max_angle);

void mapobj_act_a_spawn_burst(MapObjActAEffect *effect);
s32 mapobj_act_a_steer_toward(MapObjActAEffect *effect, f32 *target_pos, f32 *rot);
void mapobj_act_a_offset_orbit_pos(MapObjActAEffect *effect, MapObjActATarget *target);
void mapobj_act_a_init_fade_on(MapObjActAEffect *effect);
void mapobj_act_a_update_height(MapObjActAEffect *effect);
void mapobj_act_a_init_fade_off(MapObjActAEffect *effect);
void mapobj_act_a_noop(void);
void mapobj_act_a_update_vortex(MapObjActAEffect *effect);
void mapobj_act_a_vortex_hover(MapObjActAEffect *effect);

#endif

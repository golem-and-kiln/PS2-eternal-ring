/* Map object effect primitives: no-op, drift fade init, sphere orbit, spiral rise, and bounce init. */
#ifndef ER_MAP_OBJECT_MAPOBJ_ACT_B_H
#define ER_MAP_OBJECT_MAPOBJ_ACT_B_H

#include "common.h"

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
    s32 scale_delay;   /* 0x5C */
    s32 step_count;    /* 0x60 */
    s32 step_inc;      /* 0x64 */
    u8 pad_68[7];      /* 0x68 */
    u8 sub_mode;       /* 0x6F */
    f32 speed;         /* 0x70 */
    union {
        f32 vel[3];
        struct {
            f32 center_x;
            f32 center_z;
            f32 yaw_vel;
        } spiral;
    } motion;          /* 0x74 */
    f32 drag;          /* 0x80 */
    f32 alpha_limit;   /* 0x84 */
    f32 osc_base;      /* 0x88 */
    f32 osc_amp;       /* 0x8C */
} MapObjActBEffect;

extern f32 game_camera[];

void mapobj_act_b_noop_a(void);
void mapobj_act_b_noop_b(void);
void mapobj_act_b_drift_fade_init(MapObjActBEffect *effect);
void mapobj_act_b_sphere_orbit_init(MapObjActBEffect *effect);
void mapobj_act_b_sphere_orbit_update(MapObjActBEffect *effect);
void mapobj_act_b_spiral_rise_init_a(MapObjActBEffect *effect);
void mapobj_act_b_spiral_rise_update_a(MapObjActBEffect *effect);
void mapobj_act_b_spiral_rise_init_b(MapObjActBEffect *effect);
void mapobj_act_b_bounce_init(MapObjActBEffect *effect);

#endif

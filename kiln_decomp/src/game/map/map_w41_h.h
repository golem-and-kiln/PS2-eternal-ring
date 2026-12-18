/* Aerial flyer takeoff and hover/attack dispatch step handlers. */
#ifndef ER_MAP_MAP_W41_H_H
#define ER_MAP_MAP_W41_H_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4];      /* 0x090 */
} MapW41HActor;

typedef struct {
    MapW41HActor *actor; /* 0x000 */
    u8 pad_04[0x08];     /* 0x004 */
    s8 descend_flag;     /* 0x00C */
    s8 move_active;      /* 0x00D */
    u8 pad_0E[0x16];     /* 0x00E */
    s32 action_timer;    /* 0x024 */
    u8 pad_28[0x44];     /* 0x028 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x10];     /* 0x070 */
    f32 spawn_pos[4];    /* 0x080 */
    f32 velocity[4];     /* 0x090 */
} MapW41HCtrl;

void map_w41_h_flyer_takeoff(MapW41HCtrl *ctrl, MapW41HActor *actor);
void map_w41_h_flyer_hover(MapW41HCtrl *ctrl);

extern s32 pad_buttons_pressed;
extern f32 map_w41_h_flyer_takeoff_vel_y;

#endif

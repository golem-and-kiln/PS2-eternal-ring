/* Enemy flyer takeoff and ranged attack behavior handlers. */
#ifndef ER_MAP_MAP_W38_H_H
#define ER_MAP_MAP_W38_H_H

#include "common.h"

typedef struct {
    u8 pad_00[0x70]; /* 0x00 */
    f32 forward[4];  /* 0x70 */
    u8 pad_80[0x10]; /* 0x80 */
    f32 pos[4];      /* 0x90 */
} MapW38HFlyerActor;

typedef struct {
    MapW38HFlyerActor *actor; /* 0x00 */
    u8 pad_04[0x0C];          /* 0x04 */
    s32 action_timer;         /* 0x10 */
    s32 sub_timer;            /* 0x14 */
    u8 pad_18[0x14];          /* 0x18 */
    s32 move_timer;           /* 0x2C */
    u8 pad_30[0x3C];          /* 0x30 */
    s16 step_timer;           /* 0x6C */
    s16 step_state;           /* 0x6E */
    u8 pad_70[0x20];          /* 0x70 */
    f32 velocity[4];          /* 0x90 */
    u8 pad_A0[0x10];          /* 0xA0 */
    f32 gravity;              /* 0xB0 */
} MapW38HFlyerCtrl;

void map_w38_h_flyer_takeoff(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target);
void map_w38_h_flyer_spit_attack(MapW38HFlyerCtrl *ctrl, MapW38HFlyerActor *target);

extern f32 map_flyer_takeoff_init_vel_y;
extern f32 map_flyer_takeoff_gravity;

#endif

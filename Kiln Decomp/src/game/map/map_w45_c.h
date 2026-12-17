/* Map flyer yaw step helper (0x0014DC98). */
#ifndef ER_MAP_MAP_W45_C_H
#define ER_MAP_MAP_W45_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapW45CActor;

typedef struct {
    u8 pad_00[0x08];   /* 0x00 */
    s8 turn_state;     /* 0x08 */
    u8 pad_09[0x3F];   /* 0x09 */
    f32 turn_speed;    /* 0x48 */
    u8 pad_4C[0x34];   /* 0x4C */
    f32 origin_pos[4]; /* 0x80 */
} MapW45CFlyerCtrl;

void map_w45_c_flyer_yaw_step(MapW45CFlyerCtrl *ctrl, MapW45CActor *actor);

extern f32 map_flyer_turn_min_deg;
extern f32 map_flyer_turn_speed_max_deg;
extern f32 map_w45_c_flyer_home_turn_deg;
extern f32 map_flyer_turn_damping;

#endif

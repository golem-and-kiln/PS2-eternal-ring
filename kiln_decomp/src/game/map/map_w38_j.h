/* Drake head/neck bone-aiming update (0x0014FA18 - 0x0014FBA0). */
#ifndef ER_MAP_MAP_W38_J_H
#define ER_MAP_MAP_W38_J_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x60]; /* 0x40 */
} MapW38JBone;       /* 0xA0 */

typedef struct {
    MapW38JBone bones[32]; /* 0x0000 */
} MapW38JModel;

typedef struct {
    u8 pad_00[0xE0];     /* 0x000 */
    MapW38JModel *model; /* 0x0E0 */
} MapW38JActor;

typedef struct {
    u8 pad_00[0x0E];  /* 0x00 */
    s8 aim_active;    /* 0x0E */
    s8 track_active;  /* 0x0F */
    u8 pad_10[0x2C];  /* 0x10 */
    f32 aim_pos[3];   /* 0x3C */
    f32 aim_y_offset; /* 0x48 */
    f32 breath_scale; /* 0x4C */
} MapW38JCtrl;

typedef struct {
    f32 pitch_min; /* 0x00 */
    f32 pitch_max; /* 0x04 */
    f32 yaw_min;   /* 0x08 */
    f32 yaw_max;   /* 0x0C */
} MapW38JAimLimits;

void map_w38_j_drake_update(MapW38JCtrl *ctrl, MapW38JActor *actor);

extern MapW38JAimLimits drake_neck_aim_limits[];
extern f32 map_w38_j_drake_idle_aim_rates[];
extern f32 map_drake_neck_aim_track_rates[];
extern f32 mapobj_drake_breath_pitch_deg;

#endif

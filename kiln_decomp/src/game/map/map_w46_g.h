/* Sentinel beacon alert/shrink and guardian init step handlers. */
#ifndef ER_MAP_MAP_W46_G_H
#define ER_MAP_MAP_W46_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0xCC]; /* 0x00 */
    void *on_death;  /* 0xCC */
} MapW46GBeaconLinked;

typedef struct {
    u8 pad_00[0x20]; /* 0x00 */
    f32 scale[3];    /* 0x20 */
} MapW46GScaleData;

typedef struct {
    u8 pad_00[0xB0];             /* 0x000 */
    f32 scale[4];                /* 0x0B0 */
    u8 pad_C0[0x3C];             /* 0x0C0 */
    MapW46GScaleData *scale_ref; /* 0x0FC */
    u8 pad_100[0x2C];            /* 0x100 */
    f32 sight_range;             /* 0x12C */
} MapW46GActor;

typedef struct {
    MapW46GActor *actor;         /* 0x000 */
    u8 pad_04[0x09];             /* 0x004 */
    s8 active_flag;              /* 0x00D */
    s8 move_flag;                /* 0x00E */
    u8 pad_0F[0x5D];             /* 0x00F */
    s16 step_timer;              /* 0x06C */
    s16 step_state;              /* 0x06E */
    u8 pad_70[0x04];             /* 0x070 */
    s16 wait_timer;              /* 0x074 */
    u8 pad_76[0x4A];             /* 0x076 */
    void *on_post_step;          /* 0x0C0 */
    void *on_hit_a;              /* 0x0C4 */
    void *on_hit_b;              /* 0x0C8 */
    void *on_die;                /* 0x0CC */
    void *can_react_a;           /* 0x0D0 */
    void *can_react_b;           /* 0x0D4 */
    void *check_sight;           /* 0x0D8 */
    u8 pad_DC[0x08];             /* 0x0DC */
    f32 sight_range_sq;          /* 0x0E4 */
    u8 pad_E8[0x04];             /* 0x0E8 */
    MapW46GBeaconLinked *linked; /* 0x0EC */
    u8 pad_F0[0x61];             /* 0x0F0 */
    u8 channel_mask_a;           /* 0x151 */
    u8 pad_152;                  /* 0x152 */
    u8 channel_mask_b;           /* 0x153 */
    u8 pad_154;                  /* 0x154 */
    u8 channel_mask_c;           /* 0x155 */
    u8 pad_156[0x05];            /* 0x156 */
    u8 channel_mask_d;           /* 0x15B */
} MapW46GCtrl;

void map_w46_g_beacon_alert_step(MapW46GCtrl *ctrl);
void map_w46_g_beacon_shrink_step(MapW46GCtrl *ctrl, MapW46GActor *actor);
void map_w46_g_guardian_init(MapW46GCtrl *ctrl);

extern f32 map_guardian_sight_range;

#endif

/* Winged and flyer map entity strafe attack and evade behaviors. */
#ifndef ER_MAP_MAP_W48_E_H
#define ER_MAP_MAP_W48_E_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x60]; /* 0x40 */
} MapW48EBone;       /* 0xA0 */

typedef struct {
    u8 pad_00[0x50];     /* 0x000 */
    f32 world_mat[4][4]; /* 0x050 */
    f32 pos[4];          /* 0x090 */
    u8 pad_A0[0x40];     /* 0x0A0 */
    MapW48EBone *bones;  /* 0x0E0 */
} MapW48EActor;

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    void *owner;     /* 0x08 */
    u8 pad_0C[0x44]; /* 0x0C */
    f32 pos[4];      /* 0x50 */
} MapW48ECollider;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
} MapW48EHitInfo;

typedef struct {
    MapW48EActor *actor; /* 0x000 */
    u8 pad_04[0x0C];     /* 0x004 */
    s32 action_param;    /* 0x010 */
    u8 pad_14[0x2C];     /* 0x014 */
    s32 sub_mode;        /* 0x040 */
    u8 pad_44[0x28];     /* 0x044 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[4];        /* 0x070 */
    s16 wait_limit;      /* 0x074 */
} MapW48EWingCtrl;

typedef struct {
    MapW48EActor *actor; /* 0x000 */
    u8 pad_04[0x38];     /* 0x004 */
    f32 roll_angle;      /* 0x03C */
} MapW48EFlyerCtrl;

void map_w48_e_wing_strafe_shoot(MapW48EWingCtrl *ctrl);
s32 map_w48_e_winged_fire_spell(MapW48EWingCtrl *ctrl, s32 anim_id, s32 step_timer);
void map_w48_e_flyer_evade_check(MapW48EFlyerCtrl *ctrl, MapW48ECollider *collider, MapW48EHitInfo *hit_info);

extern sceVu0FMATRIX identity_matrix;
extern f32 mapobj_flyer_strafe_speed;

#endif

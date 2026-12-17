/* Map W35 J guardian leap attack, head aim, and sight-check handlers. */
#ifndef ER_MAP_MAP_W35_J_H
#define ER_MAP_MAP_W35_J_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4];/* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 skip_anim;    /* 0x88 */
    u8 pad_89[0x17]; /* 0x89 */
} MapW35JBone;       /* 0xA0 */

typedef struct {
    MapW35JBone bones[32]; /* 0x00 */
} MapW35JModel;

typedef struct {
    u8 pad_00[0x90];      /* 0x00 */
    f32 pos[4];           /* 0x90 */
    u8 pad_A0[0x40];      /* 0xA0 */
    MapW35JModel *model;  /* 0xE0 */
} MapW35JActor;

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    void *owner;     /* 0x08 */
    u8 pad_0C[0x44]; /* 0x0C */
    f32 hit_pos[4];  /* 0x50 */
} MapW35JHit;

typedef struct {
    MapW35JActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 part_flag;        /* 0x008 */
    u8 pad_09[0x04];     /* 0x009 */
    s8 active_flag;      /* 0x00D */
    s8 anim_mode;        /* 0x00E */
    s8 track_target;     /* 0x00F */
    u8 pad_10[0x44];     /* 0x010 */
    f32 jump_height;     /* 0x054 */
    u8 pad_58[0x02];     /* 0x058 */
    u8 state_flags;      /* 0x05A */
    u8 pad_5B[0x11];     /* 0x05B */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x20];     /* 0x070 */
    f32 vel[4];          /* 0x090 */
    u8 pad_A0[0x10];     /* 0x0A0 */
    f32 gravity;         /* 0x0B0 */
    u8 pad_B4[0x7C];     /* 0x0B4 */
    f32 *target_pos;     /* 0x130 */
} MapW35JCtrl;

void map_w35_j_leap_attack(MapW35JCtrl *ctrl, MapW35JActor *actor);
void map_w35_j_calc_leap_vel(MapW35JCtrl *ctrl);
void map_w35_j_check_target_in_sight(MapW35JCtrl *ctrl, MapW35JHit *hit);
s32 map_w35_j_can_react_a(MapW35JCtrl *ctrl);
s32 map_w35_j_can_react_b(MapW35JCtrl *ctrl);
s32 map_w35_j_is_idle_anim(MapW35JCtrl *ctrl);

extern f32 zone_b_jump_gravity;
extern f32 map_guardian_leap_init_vel_y;

#endif

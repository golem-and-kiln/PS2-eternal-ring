/* Map W30 F guardian patrol, turn-direction, alert dispatch, and attack handlers. */
#ifndef ER_MAP_MAP_W30_F_H
#define ER_MAP_MAP_W30_F_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW30FBone;

typedef struct {
    MapW30FBone bones[32]; /* 0x00 */
} MapW30FModel;

typedef struct {
    u8 pad_00[0x50];      /* 0x00 */
    f32 forward[4];       /* 0x50 */
    u8 pad_60[0x30];      /* 0x60 */
    f32 pos[4];           /* 0x90 */
    u8 pad_A0[0x40];      /* 0xA0 */
    MapW30FModel *model;  /* 0xE0 */
} MapW30FActor;

typedef struct {
    u8 pad_00[0x0D];    /* 0x00 */
    s8 active_flag;     /* 0x0D */
    s8 move_flag;       /* 0x0E */
    s8 target_flag;     /* 0x0F */
    s32 action_timer;   /* 0x10 */
    s32 cooldown_timer; /* 0x14 */
    u8 pad_18[0x18];    /* 0x18 */
    f32 move_accel;     /* 0x30 */
    u8 pad_34[0x38];    /* 0x34 */
    s16 step_timer;     /* 0x6C */
    s16 step_state;     /* 0x6E */
    u8 pad_70[0x04];    /* 0x70 */
    s16 wait_timer;     /* 0x74 */
    u8 pad_76[0x0A];    /* 0x76 */
    f32 home_pos[4];    /* 0x80 */
    u8 pad_90[0xBC];    /* 0x90 */
    f32 jump_dist;      /* 0x14C */
} MapW30FCtrl;

void map_w30_f_idle_nop(void);
void map_w30_f_patrol_step(MapW30FCtrl *ctrl, MapW30FActor *actor);
f32 map_w30_f_choose_turn_dir(MapW30FCtrl *ctrl, MapW30FActor *actor);
void map_w30_f_alert_dispatch(MapW30FCtrl *ctrl);
void map_w30_f_attack_step(MapW30FCtrl *ctrl, MapW30FActor *actor);

extern f32 map_zone_b_attack_backstep_speed;
extern f32 map_w30_f_attack_move_accel;
extern f32 map_w30_f_attack_recoil_speed;
extern f32 map_zone_b_attack_move_accel;
extern f32 map_w30_f_attack_recoil_accel;

#endif

/* Flying/hovering enemy collision-action behaviors (0x0013E678 - 0x0013F067). */
#ifndef ER_COLLISION_COLLISION_ACT_A_H
#define ER_COLLISION_COLLISION_ACT_A_H

#include "common.h"

typedef struct {
    f32 mat[4][4];    /* 0x00 */
    u8 pad40[0x10];   /* 0x40 */
    f32 euler[4];     /* 0x50 */
    u8 pad60[0x2C];   /* 0x60 */
    u16 state_id;     /* 0x8C */
    u8 pad8E[0x12];   /* 0x8E */
} CollisionActABone;  /* 0xA0 */

typedef struct {
    CollisionActABone bones[25];
} CollisionActAModel;

typedef struct {
    u8 pad00[0x90];            /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 padB0[0x30];            /* 0x0B0 */
    CollisionActAModel *model; /* 0x0E0 */
} CollisionActAActor;

typedef struct CollisionActACtrl CollisionActACtrl;

struct CollisionActACtrl {
    CollisionActAActor *actor;  /* 0x000 */
    u8 pad04[0x04];             /* 0x004 */
    s8 hit_flag;                /* 0x008 */
    u8 pad09[0x04];             /* 0x009 */
    s8 voice_active;            /* 0x00D */
    u8 pad0E;                   /* 0x00E */
    s8 track_flag;              /* 0x00F */
    u8 pad10[0x10];             /* 0x010 */
    s32 wing_angle_a;           /* 0x020 */
    s32 wing_angle_b;           /* 0x024 */
    s32 wing_dir_a;             /* 0x028 */
    s32 wing_dir_b;             /* 0x02C */
    u8 pad30[0x10];             /* 0x030 */
    f32 aim_pos[3];             /* 0x040 */
    f32 move_yaw;               /* 0x04C */
    u8 pad50[0x1C];             /* 0x050 */
    s16 step_timer;             /* 0x06C */
    s16 step_state;             /* 0x06E */
    u8 pad70[0x10];             /* 0x070 */
    f32 spawn_pos[4];           /* 0x080 */
    f32 velocity[4];            /* 0x090 */
    u8 padA0[0x48];             /* 0x0A0 */
    CollisionActACtrl *parent;  /* 0x0E8 */
    CollisionActACtrl *child;   /* 0x0EC */
    CollisionActACtrl *sibling; /* 0x0F0 */
    u8 padF4[0x3C];             /* 0x0F4 */
    f32 *target_pos;            /* 0x130 */
};

void collision_act_a_wing_flap_update(CollisionActACtrl *ctrl, CollisionActAActor *actor);
void collision_act_a_free_voice(CollisionActACtrl *ctrl);
void collision_act_a_alloc_voice(CollisionActACtrl *ctrl);
void collision_act_a_sync_spawn_pos(CollisionActACtrl *ctrl);
s32 collision_act_a_has_active_track(CollisionActACtrl *ctrl);
void collision_act_a_steer_approach(CollisionActACtrl *ctrl, CollisionActAActor *actor);
void collision_act_a_attack(CollisionActACtrl *ctrl, CollisionActAActor *actor);
void collision_act_a_push_recover(CollisionActACtrl *ctrl);

extern f32 flyer_hover_turn_rate;
extern f32 flyer_hover_step_min;
extern f32 flyer_hover_step_max;
extern f32 flyer_hover_lift_bias;
extern f32 flyer_steer_max_xz_speed;

#endif

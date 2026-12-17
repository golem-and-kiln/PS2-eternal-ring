/* Player/unit flyer and stalker behavior state machines and callbacks. */
#ifndef ER_PLAYER_PLAYER_BEHAV_H
#define ER_PLAYER_PLAYER_BEHAV_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    f32 rot[4]; /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 visible; /* 0x88 */
    u8 anim_active; /* 0x89 */
    u16 pad_8A; /* 0x8A */
    u16 state_id; /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} PlayerBehavBone; /* 0xA0 */

typedef struct {
    PlayerBehavBone bones[22]; /* 0x000 */
} PlayerBehavModel;

typedef struct {
    u8 pad_00[0x50]; /* 0x000 */
    f32 world_mat[4][4]; /* 0x050 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 pad_B0[0x30]; /* 0x0B0 */
    PlayerBehavModel *model; /* 0x0E0 */
    u8 pad_E4[0x63]; /* 0x0E4 */
    u8 anim_flags; /* 0x147 */
} PlayerBehavActor;

typedef struct PlayerBehavCtrl PlayerBehavCtrl;

struct PlayerBehavCtrl {
    PlayerBehavActor *actor; /* 0x000 */
    u8 pad_04[0x0A]; /* 0x004 */
    s8 phase; /* 0x00E */
    s8 sub_phase; /* 0x00F */
    s32 action_timer; /* 0x010 */
    s32 sub_timer; /* 0x014 */
    u8 pad_18[0x30]; /* 0x018 */
    f32 hover_height; /* 0x048 */
    u8 pad_4C[0x08]; /* 0x04C */
    f32 jump_height; /* 0x054 */
    u8 pad_58[0x14]; /* 0x058 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad_70[0x04]; /* 0x070 */
    u16 wait_timer; /* 0x074 */
    u8 pad_76[0x0A]; /* 0x076 */
    f32 anchor_pos[4]; /* 0x080 */
    f32 velocity[4]; /* 0x090 */
    u8 pad_A0[0x10]; /* 0x0A0 */
    f32 gravity; /* 0x0B0 */
    u8 pad_B4[0x34]; /* 0x0B4 */
    PlayerBehavCtrl *parent; /* 0x0E8 */
    u8 pad_EC[0x44]; /* 0x0EC */
    f32 *target_pos; /* 0x130 */
};

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    PlayerBehavCtrl *owner; /* 0x08 */
} PlayerBehavHitInfo;

s32 player_behav_check_owner_hit(PlayerBehavCtrl *ctrl, PlayerBehavHitInfo *hit);
void player_behav_copy_parent_bone(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_flyer_perch_wait(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_flyer_dispatch(PlayerBehavCtrl *ctrl);
void player_flyer_return_anchor(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_flyer_hover_attack(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_flyer_on_hit(PlayerBehavCtrl *ctrl);
void player_flyer_on_die(PlayerBehavCtrl *ctrl);
void player_flyer_noop_a(void);
void player_flyer_noop_b(void);
void player_stalker_idle(PlayerBehavCtrl *ctrl);
void player_stalker_hover_pause(PlayerBehavCtrl *ctrl);
void player_stalker_calc_leap_vel(PlayerBehavCtrl *ctrl);
void player_stalker_on_die_fx(PlayerBehavCtrl *ctrl);
void player_stalker_on_hit(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_stalker_on_event(PlayerBehavCtrl *ctrl, PlayerBehavActor *target);
void player_stalker_on_die(PlayerBehavCtrl *ctrl, void *target);

extern f32 player_flyer_chase_accel;
extern f32 player_flyer_takeoff_speed;
extern f32 stalker_leap_init_vel_y;
extern f32 player_stalker_leap_gravity;

#endif

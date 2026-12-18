/* Enemy flyer, stalker, and hover behavior structs and prototypes. */
#ifndef ER_ENEMY_ENEMY_BEHAV_H
#define ER_ENEMY_ENEMY_BEHAV_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    u8 pad40[0x48]; /* 0x40 */
    u8 visible; /* 0x88 */
    u8 pad89[3]; /* 0x89 */
    u16 state_id; /* 0x8C */
    u8 pad8E[0x12]; /* 0x8E */
} EnemyBehavBone; /* 0xA0 */

typedef struct {
    EnemyBehavBone bones[16]; /* 0x000 */
} EnemyBehavModel;

typedef struct {
    u8 pad00[0x70]; /* 0x000 */
    f32 forward[4]; /* 0x070 */
    u8 pad80[0x10]; /* 0x080 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 padB0[0x30]; /* 0x0B0 */
    EnemyBehavModel *model; /* 0x0E0 */
    u8 padE4[0x63]; /* 0x0E4 */
    u8 anim_flags; /* 0x147 */
} EnemyBehavActor;

typedef struct {
    EnemyBehavActor *actor; /* 0x000 */
    u8 pad04[4]; /* 0x004 */
    s8 anim_sub; /* 0x008 */
    u8 pad09[5]; /* 0x009 */
    s8 phase_a; /* 0x00E */
    s8 phase_b; /* 0x00F */
    s32 action_timer; /* 0x010 */
    s32 sub_timer; /* 0x014 */
    u8 pad18[0x10]; /* 0x018 */
    s32 move_mode; /* 0x028 */
    s32 move_timer; /* 0x02C */
    u8 pad30[0x18]; /* 0x030 */
    f32 aim_yaw; /* 0x048 */
    f32 turn_dir; /* 0x04C */
    u8 pad50[4]; /* 0x050 */
    f32 jump_height; /* 0x054 */
    u8 pad58[2]; /* 0x058 */
    u8 flags; /* 0x05A */
    u8 pad5B[0x11]; /* 0x05B */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u16 prev_step_timer; /* 0x070 */
    u16 prev_step_state; /* 0x072 */
    s16 wait_limit; /* 0x074 */
    u64 sub_flag_a : 1; /* 0x076 */
    u64 sub_flag_b : 1; /* 0x076 */
    u8 pad78[0x18]; /* 0x078 */
    f32 velocity[4]; /* 0x090 */
    u8 padA0[0x10]; /* 0x0A0 */
    f32 gravity; /* 0x0B0 */
    u8 padB4[0x0C]; /* 0x0B4 */
    void *on_update; /* 0x0C0 */
    void *on_hit_a; /* 0x0C4 */
    void *on_hit_b; /* 0x0C8 */
    void *on_damage; /* 0x0CC */
    u8 padD0[0x10]; /* 0x0D0 */
    void *on_die_fx; /* 0x0E0 */
    u8 padE4[0x14]; /* 0x0E4 */
    void *on_wake; /* 0x0F8 */
    u8 padFC[0x34]; /* 0x0FC */
    f32 *target_pos; /* 0x130 */
    u8 pad134[0x18]; /* 0x134 */
    f32 aim_threshold; /* 0x14C */
    u8 pad150[4]; /* 0x150 */
    s8 sub_param; /* 0x154 */
} EnemyBehavCtrl;

void enemy_leap_slam(EnemyBehavCtrl *ctrl);
void enemy_leap_pursue(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_behav_step_sub(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_behav_recover_push(EnemyBehavCtrl *ctrl);
void enemy_behav_hit_react(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_behav_burst_die(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
s32 enemy_check_strafe_input(EnemyBehavCtrl *ctrl);
void enemy_set_orbit_dir(EnemyBehavCtrl *ctrl, f32 dir);
s32 enemy_update_strafe_approach(EnemyBehavCtrl *ctrl);
void enemy_flip_orbit_dir(EnemyBehavCtrl *ctrl);
void enemy_flyer_idle(EnemyBehavCtrl *ctrl);
void enemy_flyer_swoop(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_flyer_pause(EnemyBehavCtrl *ctrl);
void enemy_flyer_on_hit(EnemyBehavCtrl *ctrl);
void enemy_flyer_on_wake(EnemyBehavCtrl *ctrl);
void enemy_stalker_init(EnemyBehavCtrl *ctrl);
void enemy_stalker_patrol(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_stalker_wait(EnemyBehavCtrl *ctrl);
void enemy_stalker_die_fade(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
void enemy_hover_orbit(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);

extern f32 map_enemy_xz_vel_decay;
extern f32 enemy_leap_gravity;
extern f32 enemy_leap_slam_init_vel_y;
extern f32 enemy_leap_slam_forward_speed;
extern f32 enemy_hit_react_sfx_state_id;
extern f32 enemy_action_vel_decay;
extern f32 map_enemy_strafe_stop_speed;
extern f32 enemy_flyer_swoop_speed;
extern f32 enemy_flyer_swoop_speed_decay;
extern f32 enemy_flyer_swoop_stop_speed;

#endif

/* Wyvern boss target-band dispatch and chase state machine (0x00155BA0 - 0x00156177). */
#ifndef ER_ENEMY_ENEMY_W30_A_H
#define ER_ENEMY_ENEMY_W30_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} EnemyW30AActor;

typedef struct EnemyW30ACtrl EnemyW30ACtrl;

struct EnemyW30ACtrl {
    EnemyW30AActor *actor;      /* 0x000 */
    u8 pad_04[8];               /* 0x004 */
    s8 hit_flag;                /* 0x00C */
    u8 pad_0D[2];               /* 0x00D */
    s8 track_target;            /* 0x00F */
    s32 action_timer;           /* 0x010 */
    s32 loop_count;             /* 0x014 */
    u8 pad_18[0x28];            /* 0x018 */
    s32 turn_count;             /* 0x040 */
    u8 pad_44[8];               /* 0x044 */
    EnemyW30ACtrl *linked_ctrl; /* 0x04C */
    u8 pad_50[0x1C];            /* 0x050 */
    s16 step_timer;             /* 0x06C */
    s16 step_state;             /* 0x06E */
    u8 pad_70[4];               /* 0x070 */
    s16 wait_limit;             /* 0x074 */
    u8 pad_76[0xBA];            /* 0x076 */
    f32 *target_pos;            /* 0x130 */
};

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void entity_w31_d_call_step_handler(void *ctrl, void *handler);
// match: entity_w31_d_queue_step_handler returns s32 in retail, used as tail return in enemy_w30_a_dispatch_by_band
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_ctrl_get_target_band(EnemyW30ACtrl *ctrl);
extern f32 entity_ctrl_abs_yaw_diff_to_target(EnemyW30ACtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_act_c_blend_channels(EnemyW30ACtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern void enemy_act_c_lunge(EnemyW30ACtrl *ctrl, EnemyW30AActor *actor);
extern void enemy_wyvern_action_idle(EnemyW30ACtrl *ctrl);
extern void enemy_wyvern_reset_swim(EnemyW30ACtrl *ctrl);
extern s32 enemy_wyvern_step_swim(EnemyW30ACtrl *ctrl, s32 unused, s32 sync_sub);
extern s32 enemy_wyvern_check_dead(EnemyW30ACtrl *ctrl);
extern void enemy_wyvern_init_setup(EnemyW30ACtrl *ctrl, EnemyW30AActor *actor);
extern void enemy_wyvern_close_attack_step(EnemyW30ACtrl *ctrl);
extern void enemy_w37_j_wyvern_sweep_step(EnemyW30ACtrl *ctrl);

extern f32 enemy_wyvern_chase_turn_interval;
extern f32 enemy_wyvern_chase_yaw_thresh_deg;

f32 enemy_w30_a_linked_dist_xz(EnemyW30ACtrl *ctrl);
void enemy_w30_a_nop_a(void);
void enemy_w30_a_nop_b(void);
s32 enemy_w30_a_dispatch_by_band(EnemyW30ACtrl *ctrl, void *mid_handler, void *far_handler);
void enemy_w30_a_enter_wyvern_init(EnemyW30ACtrl *ctrl);
void enemy_w30_a_wyvern_alert(EnemyW30ACtrl *ctrl);
void enemy_w30_a_wyvern_chase(EnemyW30ACtrl *ctrl);

#endif

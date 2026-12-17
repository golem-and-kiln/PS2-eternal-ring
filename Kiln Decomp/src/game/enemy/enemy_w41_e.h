/* Wyvern boss close-range combo attack step handler (0x00156420 - 0x00156677). */
#ifndef ER_ENEMY_ENEMY_W41_E_H
#define ER_ENEMY_ENEMY_W41_E_H

#include "common.h"

typedef struct {
    u8 pad_00[4]; /* 0x000 */
} EnemyW41EActor;

typedef struct {
    u8 pad_00[8];     /* 0x000 */
    s8 hit_applied;   /* 0x008 */
    u8 pad_09[6];     /* 0x009 */
    s8 track_target;  /* 0x00F */
    s32 action_timer; /* 0x010 */
    s32 hit_count;    /* 0x014 */
    s32 miss_count;   /* 0x018 */
    u8 pad_1C[0x24];  /* 0x01C */
    s32 turn_count;   /* 0x040 */
    u8 pad_44[0x28];  /* 0x044 */
    s16 step_timer;   /* 0x06C */
    s16 step_state;   /* 0x06E */
} EnemyW41ECtrl;

extern void enemy_w30_a_wyvern_alert(EnemyW41ECtrl *ctrl);
// match: retail caller passes actor in $a0 to empty enemy_wyvern_nop stub
extern void enemy_wyvern_nop(EnemyW41EActor *actor);
extern s32 entity_act_c_blend_or_play(EnemyW41ECtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend,
                                      f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(EnemyW41EActor *actor, s32 channel, s32 anim_id);
extern f32 entity_ctrl_abs_yaw_diff_to_target(EnemyW41ECtrl *ctrl);
extern f32 entity_ctrl_dist_xz_to_target(EnemyW41ECtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_try_apply(EnemyW41ECtrl *ctrl, s32 mode);
extern s32 entity_w31_d_queue_step_handler(EnemyW41ECtrl *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(EnemyW41ECtrl *ctrl, f32 speed);
extern s32 entity_play_actor_anim(EnemyW41EActor *actor, s32 channel, s32 anim_id, s32 loop);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(EnemyW41ECtrl *ctrl, s32 channel);

extern f32 enemy_wyvern_combo_yaw_deg;
extern f32 enemy_wyvern_combo_max_dist;
extern f32 enemy_wyvern_combo_windup_ticks;
extern f32 enemy_wyvern_combo_turn_rate;

void enemy_w41_e_wyvern_combo_step(EnemyW41ECtrl *ctrl, EnemyW41EActor *actor);

#endif

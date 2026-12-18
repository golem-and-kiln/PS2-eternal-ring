/* Wyvern boss sweep step handler (0x00156678 - 0x0015688F). */
#ifndef ER_ENEMY_ENEMY_W37_J_H
#define ER_ENEMY_ENEMY_W37_J_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x00 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EnemyW37JBone;     /* 0xA0 */

typedef struct {
    EnemyW37JBone bones[16]; /* 0x000 */
} EnemyW37JModel;

typedef struct {
    u8 pad_00[0xE0];       /* 0x00 */
    EnemyW37JModel *model; /* 0xE0 */
} EnemyW37JActor;

typedef struct {
    u8 pad_00[0x0F];  /* 0x00 */
    s8 track_target;  /* 0x0F */
    s32 action_timer; /* 0x10 */
    s32 blend_frames; /* 0x14 */
    s32 sweep_dir;    /* 0x18 */
    u8 pad_1C[4];     /* 0x1C */
    s32 wait_timer;   /* 0x20 */
    u8 pad_24[0x1C];  /* 0x24 */
    s32 turn_count;   /* 0x40 */
    f32 ease_val;     /* 0x44 */
    f32 turn_angle;   /* 0x48 */
    u8 pad_4C[0x20];  /* 0x4C */
    s16 step_timer;   /* 0x6C */
    s16 step_state;   /* 0x6E */
} EnemyW37JCtrl;

extern s32 entity_act_c_blend_channels(EnemyW37JCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_is_anim_finished(EnemyW37JActor *actor, s32 channel, s32 anim_id);
extern void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(EnemyW37JCtrl *ctrl, void *handler);
extern void enemy_w30_a_wyvern_alert(EnemyW37JCtrl *ctrl);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(EnemyW37JCtrl *ctrl, s32 channel);
extern void enemy_w46_d_wyvern_spawn_breath(EnemyW37JCtrl *ctrl, EnemyW37JActor *actor);

extern f32 enemy_wyvern_sweep_turn_deg;

void enemy_w37_j_wyvern_sweep_step(EnemyW37JCtrl *ctrl, EnemyW37JActor *actor);

#endif

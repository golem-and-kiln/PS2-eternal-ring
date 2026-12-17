/* Enemy spawn helpers, hop-step state machine, and noop stub (0x001534D8 - 0x0015369B, 0x0015B178). */
#ifndef ER_ENEMY_ENEMY_W44_I_H
#define ER_ENEMY_ENEMY_W44_I_H

#include "common.h"

typedef struct EnemyW44ICtrl EnemyW44ICtrl;

struct EnemyW44ICtrl {
    u8 pad_00[0x5A];        /* 0x000 */
    u8 flags;               /* 0x05A */
    u8 pad_5B[0x11];        /* 0x05B */
    s16 step_timer;         /* 0x06C */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x20];        /* 0x070 */
    f32 velocity[4];        /* 0x090 */
    u8 pad_A0[0x4C];        /* 0x0A0 */
    EnemyW44ICtrl *child;   /* 0x0EC */
    EnemyW44ICtrl *sibling; /* 0x0F0 */
};

extern void entity_act_e_deactivate(EnemyW44ICtrl *ctrl);
extern s32 entity_ctrl_apply_vertical_step(EnemyW44ICtrl *ctrl, f32 delta_y);
extern void entity_free_voice(EnemyW44ICtrl *ctrl, s32 stop_flag);
// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(EnemyW44ICtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 entity_w31_d_turn_toward_target(EnemyW44ICtrl *ctrl, f32 speed);
extern s32 entity_w41_b_has_entity_id(EnemyW44ICtrl *ctrl, s32 entity_id);

s32 enemy_w44_i_count_active_spawns(EnemyW44ICtrl *ctrl);
void enemy_w44_i_deactivate_spawns(EnemyW44ICtrl *ctrl);
void enemy_w44_i_hop_step(EnemyW44ICtrl *ctrl);
void enemy_w44_i_noop(void);

#endif

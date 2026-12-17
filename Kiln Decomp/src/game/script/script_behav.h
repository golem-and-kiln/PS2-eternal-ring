/* Script-driven guard and boss entity behavior state machines. */
#ifndef ER_SCRIPT_SCRIPT_BEHAV_H
#define ER_SCRIPT_SCRIPT_BEHAV_H

#include "common.h"

typedef struct {
    f32 mat[4][4];
    u8 pad_40[0x38];
    u8 sub_flag;
    u8 pad_79[0x0F];
    u8 visible;
    u8 pad_89[3];
    u16 state_id;
    u8 pad_8E[0x12];
} ScriptBehavBone;

typedef struct {
    ScriptBehavBone bones[20];
} ScriptBehavModel;

typedef struct {
    u8 pad_00[0x36];
    u8 pad_36;
} ScriptBehavActorSub;

typedef struct {
    u8 pad_00[0x70];
    f32 forward[4];
    u8 pad_80[0x10];
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    u8 pad_C0[0x20];
    ScriptBehavModel *model;
    u8 pad_E4[0x18];
    ScriptBehavActorSub *sub_fc;
    u8 pad_100[0x2C];
    f32 clip_dist;
    u8 pad_130[0x17];
    u8 anim_flags;
} ScriptBehavActor;

typedef struct {
    u8 pad_00[0x30];
    f32 param_30;
} ScriptBehavEffect;

typedef struct ScriptBehavCtrl ScriptBehavCtrl;

typedef void (*ScriptBehavUpdateFn)(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
typedef void (*ScriptBehavHitFn)(ScriptBehavCtrl *ctrl);
typedef void (*ScriptBehavDamageFn)(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);

struct ScriptBehavCtrl {
    ScriptBehavActor *actor;
    u16 entity_id;
    u8 pad_06[2];
    s8 hit_flag;
    u8 pad_09[3];
    s8 phase;
    u8 pad_0D[3];
    s32 timer_10;
    s32 count_14;
    s32 count_18;
    s32 countdown;
    u8 pad_20[4];
    s32 action_timer;
    u8 pad_28[4];
    f32 *anchor_pos;
    f32 prev_dist;
    f32 delta_yaw;
    f32 saved_pos_x;
    f32 saved_pos_z;
    f32 dir_x;
    union {
        f32 range_limit;
        f32 dir_z;
    } alt;
    f32 turn_offset;
    f32 move_speed;
    u8 pad_50[0x14];
    s16 health;
    u8 pad_66[4];
    u16 flags_6a;
    s16 step_timer;
    s16 step_state;
    u8 pad_70[4];
    s16 wait_limit;
    u8 pad_76[0x0A];
    f32 anchor_buf[4];
    f32 velocity[4];
    u8 pad_A0[0x10];
    f32 accel_y;
    u8 pad_B4[0x0C];
    ScriptBehavUpdateFn on_update;
    ScriptBehavHitFn on_hit_a;
    ScriptBehavHitFn on_hit_b;
    ScriptBehavDamageFn on_damage;
    void *on_unk_d0;
    void *on_unk_d4;
    void *on_unk_d8;
    u8 pad_DC[8];
    f32 param_e4;
    ScriptBehavCtrl *parent;
    ScriptBehavCtrl *child;
    ScriptBehavCtrl *sibling;
    u8 pad_F4[4];
    void *on_alt_hit;
    u8 pad_FC[0x34];
    f32 *target_pos;
    u8 pad_134[8];
    f32 max_angle;
    u8 pad_140[0x16];
    s8 state_flag;
};

void script_behav_hit_return_a(ScriptBehavCtrl *ctrl);
void script_behav_burst_run(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_hit_return_b(ScriptBehavCtrl *ctrl);
void script_behav_set_handlers_a(ScriptBehavCtrl *ctrl);
void script_behav_set_handlers_b(ScriptBehavCtrl *ctrl);
void script_behav_set_anchor_range(ScriptBehavCtrl *ctrl, f32 *anchor_pos, f32 range_limit);
s32 script_behav_is_within_anchor(ScriptBehavCtrl *ctrl);
ScriptBehavCtrl *script_behav_find_front_peer(ScriptBehavCtrl *ctrl, ScriptBehavCtrl *node, f32 *best_dist);
void script_behav_init_action_timer(ScriptBehavCtrl *ctrl);
void script_behav_init_guard(ScriptBehavCtrl *ctrl);
void script_behav_guard_idle_enter(ScriptBehavCtrl *ctrl);
void script_behav_guard_patrol(ScriptBehavCtrl *ctrl);
void script_behav_guard_alert(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_guard_attack(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_guard_attack_end(ScriptBehavCtrl *ctrl);
void script_behav_guard_turn_wait(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_guard_update(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_guard_on_hit(ScriptBehavCtrl *ctrl);
void script_behav_guard_on_damage(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_behav_guard_reset_anim(ScriptBehavCtrl *ctrl);
void script_behav_set_shield_flag(ScriptBehavCtrl *ctrl, s32 enabled);
s32 script_behav_is_shield_up(ScriptBehavCtrl *ctrl);
ScriptBehavEffect *script_behav_drop_shield(ScriptBehavCtrl *ctrl, f32 y_offset);
void script_behav_drop_shield_zero(ScriptBehavCtrl *ctrl);
void script_behav_boss_idle(ScriptBehavCtrl *ctrl);
void script_behav_boss_alert(ScriptBehavCtrl *ctrl);

extern f32 script_guard_init_state_timer;
extern f32 script_guard_alert_speed;
extern f32 script_guard_alert_move_accel;
extern f32 script_guard_alert_max_speed;
#endif

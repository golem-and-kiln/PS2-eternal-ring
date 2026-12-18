/* Model patrol, alert, and flyer movement action states. */
#ifndef ER_MODEL_MODEL_ACT_A_H
#define ER_MODEL_MODEL_ACT_A_H

#include "common.h"

typedef struct {
    u8 pad00[0x8C]; /* 0x000 */
    u16 bone0_state; /* 0x08C */
    u8 pad8E[0x45E]; /* 0x08E */
    u16 wing_state; /* 0x4EC */
} ModelActASkeleton;

typedef struct {
    u8 pad00[0x1CA]; /* 0x000 */
    s16 model_id; /* 0x1CA */
} ModelActAModel;

typedef struct {
    u8 pad00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 padB0[0x30]; /* 0x0B0 */
    ModelActASkeleton *skeleton; /* 0x0E0 */
    u8 padE4[0x38]; /* 0x0E4 */
    ModelActAModel *model; /* 0x11C */
    u8 pad120[0x0C]; /* 0x120 */
    f32 turn_limit; /* 0x12C */
    u8 pad130[0x17]; /* 0x130 */
    u8 actor_flags; /* 0x147 */
} ModelActAActor;

typedef struct {
    ModelActAActor *actor; /* 0x000 */
    u16 state_flags; /* 0x004 */
    u8 pad06[0x02]; /* 0x006 */
    s8 hit_flag; /* 0x008 */
    u8 pad09[0x06]; /* 0x009 */
    s8 sub_phase; /* 0x00F */
    s32 turn_steps; /* 0x010 */
    u8 pad14[0x10]; /* 0x014 */
    s32 work_24; /* 0x024 */
    s32 dash_count; /* 0x028 */
    f32 *orbit_target; /* 0x02C */
    f32 saved_yaw; /* 0x030 */
    f32 target_delta; /* 0x034 */
    u8 pad38[0x10]; /* 0x038 */
    f32 turn_rate; /* 0x048 */
    f32 move_speed; /* 0x04C */
    u8 pad50[0x0A]; /* 0x050 */
    u8 ctrl_flags; /* 0x05A */
    u8 pad5B[0x11]; /* 0x05B */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[0x04]; /* 0x070 */
    s16 wait_timer; /* 0x074 */
    u8 pad76[0x1A]; /* 0x076 */
    f32 push_vec[4]; /* 0x090 */
    u8 padA0[0x20]; /* 0x0A0 */
    void *on_update; /* 0x0C0 */
    void *on_damage_a; /* 0x0C4 */
    void *on_damage_b; /* 0x0C8 */
    void *on_death; /* 0x0CC */
    u8 padD0[0x28]; /* 0x0D0 */
    void *on_alert; /* 0x0F8 */
} ModelActACtrl;

void model_act_a_init_handlers(ModelActACtrl *ctrl);
void model_act_a_idle_anim(ModelActACtrl *ctrl);
void model_act_a_patrol_turn(ModelActACtrl *ctrl, ModelActAActor *target);
void model_act_a_check_alert(ModelActACtrl *ctrl);
void model_act_a_attack_step(ModelActACtrl *ctrl, ModelActAActor *target);
void model_act_a_on_update(ModelActACtrl *ctrl, ModelActAActor *target);
void model_act_a_on_damage(ModelActACtrl *ctrl);
void model_act_a_on_alert(ModelActACtrl *ctrl);
void model_act_a_on_death(ModelActACtrl *ctrl, ModelActAActor *target);
s32 model_act_a_step_turn_anim(ModelActACtrl *ctrl);
void model_act_a_init_flyer(ModelActACtrl *ctrl);
void model_act_a_flyer_move(ModelActACtrl *ctrl);

extern f32 flyer_leap_max_speed;
extern f32 flyer_leap_max_dash_ticks;
extern f32 flyer_leap_accel;
extern f32 model_flyer_move_speed_decay;
extern f32 model_flyer_dash_stop_speed;

#endif

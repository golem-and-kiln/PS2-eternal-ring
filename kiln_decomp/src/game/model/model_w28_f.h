/* Model bipedal creature movement, attack, and sub-controller action states. */
#ifndef ER_MODEL_MODEL_W28_F_H
#define ER_MODEL_MODEL_W28_F_H

#include "common.h"

typedef struct {
    u8 pad00[0x26C]; /* 0x000 */
    u16 bone3_state; /* 0x26C */
    u8 pad26E[0x62]; /* 0x26E */
    f32 neck_pos[4]; /* 0x2D0 */
    u8 pad2E0[0x28]; /* 0x2E0 */
    u8 eye_flag; /* 0x308 */
    u8 pad309[0x747]; /* 0x309 */
    f32 jaw_pos[4]; /* 0xA50 */
    u8 padA60[0xCC]; /* 0xA60 */
    u16 sub_bone_state; /* 0xB2C */
    u8 padB2E[0x42]; /* 0xB2E */
    f32 mouth_pos[4]; /* 0xB70 */
} ModelW28FSkeleton;

typedef struct {
    u8 pad00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 padB0[0x30]; /* 0x0B0 */
    ModelW28FSkeleton *skeleton; /* 0x0E0 */
} ModelW28FActor;

typedef struct ModelW28FCtrl ModelW28FCtrl;

struct ModelW28FCtrl {
    ModelW28FActor *actor; /* 0x000 */
    u8 pad04[0x04]; /* 0x004 */
    s8 hit_flag; /* 0x008 */
    u8 pad09[0x02]; /* 0x009 */
    s8 active_flag; /* 0x00B */
    s8 stance_flag; /* 0x00C */
    s8 aim_head_flag; /* 0x00D */
    s8 aim_sub_flag; /* 0x00E */
    u8 pad0F[0x0D]; /* 0x00F */
    s32 walk_state; /* 0x01C */
    s32 walk_timer; /* 0x020 */
    s32 sub_cooldown; /* 0x024 */
    s32 sub_state; /* 0x028 */
    s32 sub_timer; /* 0x02C */
    u8 pad30[0x14]; /* 0x030 */
    s32 aggro_flag; /* 0x044 */
    u8 pad48[0x04]; /* 0x048 */
    void (*sub_handler)(ModelW28FCtrl *ctrl, ModelW28FActor *target); /* 0x04C */
    u8 pad50[0x0A]; /* 0x050 */
    u8 ctrl_flags; /* 0x05A */
    u8 pad5B[0x11]; /* 0x05B */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[0x04]; /* 0x070 */
    s16 attack_timer; /* 0x074 */
    u8 pad76[0x1A]; /* 0x076 */
    f32 push_vec[4]; /* 0x090 */
    u8 padA0[0x10]; /* 0x0A0 */
    f32 step_height; /* 0x0B0 */
    u8 padB4[0x7C]; /* 0x0B4 */
    f32 *target_pos; /* 0x130 */
};

void model_w28_f_walk_approach(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_turn_to_target(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_melee_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_leap_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_on_damage(ModelW28FCtrl *ctrl);
void model_w28_f_on_alert(ModelW28FCtrl *ctrl);
void model_w28_f_on_death(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_sub_nop(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_sub_blend_idle(ModelW28FCtrl *ctrl);
void model_w28_f_sub_watch_target(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_sub_roar_attack(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_sub_damage_idle(ModelW28FCtrl *ctrl, ModelW28FActor *target);
void model_w28_f_on_update(ModelW28FCtrl *ctrl, ModelW28FActor *target);
f32 model_w28_f_face_target(ModelW28FCtrl *ctrl, ModelW28FActor *target, f32 rate);
s32 model_w28_f_step_idle_anim(ModelW28FCtrl *ctrl, s32 timer);
void model_w28_f_reset_walk(ModelW28FCtrl *ctrl);
s32 model_w28_f_step_walk_cycle(ModelW28FCtrl *ctrl, ModelW28FActor *target);

extern f32 model_walk_blend_frames;
extern f32 model_walk_anim_speed;
extern f32 model_w28_f_walk_forward_speed;
extern f32 model_walk_cycle_accel;
extern f32 model_w28_f_walk_max_speed;
extern f32 model_walk_stop_drag;
extern f32 model_face_target_yaw_offset_deg;
extern f32 model_w28_f_leap_speed;
extern f32 model_leap_attack_xz_drag;
extern f32 model_w28_f_leap_init_vel_y;
extern f32 model_leap_attack_gravity;

#endif

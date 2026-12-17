/* Model creature turning, head/jaw bone aiming, and sub-handler helpers. */
#ifndef ER_MODEL_MODEL_W32_A_H
#define ER_MODEL_MODEL_W32_A_H

#include "common.h"

typedef struct {
    u8 pad_00[0x26C]; /* 0x000 */
    u16 bone3_state;  /* 0x26C */
} ModelW32ASkeleton;

typedef struct {
    u8 pad_00[0x90];            /* 0x000 */
    f32 pos[4];                 /* 0x090 */
    f32 rot[4];                 /* 0x0A0 */
    u8 pad_B0[0x30];            /* 0x0B0 */
    ModelW32ASkeleton *skeleton; /* 0x0E0 */
} ModelW32AActor;

typedef struct {
    ModelW32AActor *actor; /* 0x000 */
    u8 pad_04[0x09];       /* 0x004 */
    s8 aim_head_flag;      /* 0x00D */
    s8 aim_sub_flag;       /* 0x00E */
    u8 pad_0F[0x0D];       /* 0x00F */
    s32 turn_state;        /* 0x01C */
    s32 turn_timer;        /* 0x020 */
    u8 pad_24[0x04];       /* 0x024 */
    s32 sub_state;         /* 0x028 */
    s32 sub_timer;         /* 0x02C */
    u8 pad_30[0x18];       /* 0x030 */
    f32 target_yaw;        /* 0x048 */
    void *sub_handler;     /* 0x04C */
    u8 pad_50[0x40];       /* 0x050 */
    f32 velocity[4];       /* 0x090 */
    u8 pad_A0[0x90];       /* 0x0A0 */
    f32 *target_pos;       /* 0x130 */
} ModelW32ACtrl;

void model_w32_a_reset_turn(ModelW32ACtrl *ctrl);
s32 model_w32_a_step_turn_cycle(ModelW32ACtrl *ctrl, ModelW32AActor *target);
f32 model_w32_a_calc_clamped_turn_yaw(ModelW32ACtrl *ctrl, ModelW32AActor *target, f32 step_rad);
void model_w32_a_aim_head(ModelW32ACtrl *ctrl, ModelW32AActor *target);
void model_w32_a_aim_jaw(ModelW32ACtrl *ctrl, ModelW32AActor *target);
s32 model_w32_a_get_target_band_and_aim(ModelW32ACtrl *ctrl);

void model_w32_a_play_step_sfx_on_frames(ModelW32ACtrl *ctrl, s32 frame_a, s32 frame_b);
void model_w32_a_set_sub_handler(ModelW32ACtrl *ctrl, void *sub_handler);

extern f32 model_w32_a_head_aim_limits_deg[];
extern f32 model_w32_a_jaw_aim_limits_deg[];
extern f32 model_w32_a_head_aim_rate;
extern f32 model_jaw_aim_rate_deg;
extern f32 model_w32_a_aim_head_y_offset;
extern f32 model_w32_a_turn_max_deg;
extern f32 model_turn_cycle_blend_frames;
extern f32 model_w32_a_turn_lunge_speed;
extern f32 model_turn_coast_drag;
extern f32 model_turn_end_vel_decay;

#endif

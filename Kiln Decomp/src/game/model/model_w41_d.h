/* Model sentinel dash launch and bipedal creature initialization and patrol states. */
#ifndef ER_MODEL_MODEL_W41_D_H
#define ER_MODEL_MODEL_W41_D_H

#include "common.h"

typedef struct {
    u8 pad_00[0xA88]; /* 0x000 */
    u8 jaw_aim_flag;  /* 0xA88 */
} ModelW41DSkeleton;

typedef struct {
    u8 pad_00[0x90];              /* 0x000 */
    f32 pos[4];                   /* 0x090 */
    u8 pad_A0[0x40];              /* 0x0A0 */
    ModelW41DSkeleton *skeleton;  /* 0x0E0 */
} ModelW41DActor;

typedef struct {
    ModelW41DActor *actor; /* 0x000 */
    u8 pad_04[0x07];       /* 0x004 */
    s8 active_flag;        /* 0x00B */
    s8 stance_flag;        /* 0x00C */
    s8 aim_head_flag;      /* 0x00D */
    s8 aim_sub_flag;       /* 0x00E */
    u8 pad_0F;             /* 0x00F */
    s32 segment_timer;     /* 0x010 */
    s32 patrol_timer;      /* 0x014 */
    u8 pad_18[0x10];       /* 0x018 */
    s32 dash_count;        /* 0x028 */
    u8 pad_2C[0x18];       /* 0x02C */
    s32 aggro_flag;        /* 0x044 */
    u8 pad_48[0x04];       /* 0x048 */
    f32 target_yaw;        /* 0x04C */
    u8 pad_50[0x1C];       /* 0x050 */
    s16 step_timer;        /* 0x06C */
    s16 step_state;        /* 0x06E */
    u8 pad_70[0x50];       /* 0x070 */
    void *on_update;       /* 0x0C0 */
    void *on_damage_a;     /* 0x0C4 */
    void *on_damage_b;     /* 0x0C8 */
    void *on_death;        /* 0x0CC */
    u8 pad_D0[0x28];       /* 0x0D0 */
    void *on_alert;        /* 0x0F8 */
    u8 pad_FC[0x34];       /* 0x0FC */
    f32 *target_pos;       /* 0x130 */
} ModelW41DCtrl;

void model_w41_d_sentinel_start_dash(ModelW41DCtrl *ctrl, s32 band);
void model_w41_d_init_biped(ModelW41DCtrl *ctrl);
void model_w41_d_idle_or_approach(ModelW41DCtrl *ctrl);
void model_w41_d_patrol(ModelW41DCtrl *ctrl, ModelW41DActor *target);

#endif

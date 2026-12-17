/* Model combat initialization, dodge stepping, spell cast, and stalker movement states. */
#ifndef ER_MODEL_MODEL_COMBAT_STALK_H
#define ER_MODEL_MODEL_COMBAT_STALK_H

#include "common.h"
#include "model/model_ops.h"
#include "model/model_behav.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} ModelCombatStalkBone; /* 0xA0 */

typedef struct {
    ModelCombatStalkBone bones[24]; /* 0x000 */
} ModelCombatStalkSkeleton;

typedef struct {
    u8 pad_00[0x90];                    /* 0x000 */
    f32 pos[4];                         /* 0x090 */
    u8 pad_A0[0x40];                    /* 0x0A0 */
    ModelCombatStalkSkeleton *skeleton; /* 0x0E0 */
    u8 pad_E4[0x64];                    /* 0x0E4 */
    u8 channel_anims[8];                /* 0x148 */
} ModelCombatStalkActor;

typedef struct {
    f32 velocity[4]; /* 0x00 */
    f32 step_height; /* 0x10 */
    u8 anim_a;       /* 0x14 */
    u8 anim_b;       /* 0x15 */
} ModelCombatStalkDodgeCfg;

typedef struct {
    ModelCombatStalkActor *actor; /* 0x000 */
    u8 pad_04[0x04];              /* 0x004 */
    s8 hit_flag;                  /* 0x008 */
    u8 pad_09[0x27];              /* 0x009 */
    f32 saved_pos[4];             /* 0x030 */
    u8 pad_40[0x08];              /* 0x040 */
    f32 move_speed;               /* 0x048 */
    s32 target_yaw_raw;           /* 0x04C */
    u8 pad_50[0x0A];              /* 0x050 */
    u8 ctrl_flags;                /* 0x05A */
    u8 pad_5B;                    /* 0x05B */
    s16 reset_flag;               /* 0x05C */
    u8 pad_5E[0x0E];              /* 0x05E */
    s16 step_timer;               /* 0x06C */
    s16 step_state;               /* 0x06E */
    u8 pad_70[0x20];              /* 0x070 */
    f32 push_vec[4];              /* 0x090 */
    u8 pad_A0[0x10];              /* 0x0A0 */
    f32 step_height;              /* 0x0B0 */
    f32 anim_speed;               /* 0x0B4 */
    u8 pad_B8[0x08];              /* 0x0B8 */
    void *on_update;              /* 0x0C0 */
    void *on_damage_a;            /* 0x0C4 */
    void *on_damage_b;            /* 0x0C8 */
    void *on_death;               /* 0x0CC */
    u8 pad_D0[0x08];              /* 0x0D0 */
    void *on_evade_check;         /* 0x0D8 */
    u8 pad_DC[0x08];              /* 0x0DC */
    f32 alert_range_sq;           /* 0x0E4 */
} ModelCombatStalkCtrl;

void model_combat_init(ModelCombatStalkCtrl *ctrl);
void model_combat_cast_spell(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target);
void model_combat_step_arena_push(ModelCombatStalkCtrl *ctrl);
s32 model_combat_dodge_step(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target, ModelCombatStalkDodgeCfg *cfg);
void model_behav_stalk_init(ModelCombatStalkCtrl *ctrl);
void model_behav_stalk_idle(ModelCombatStalkCtrl *ctrl);
void model_behav_stalk_engage(ModelCombatStalkCtrl *ctrl, ModelCombatStalkActor *target);
void model_behav_stalk_move_range(ModelCombatStalkCtrl *ctrl, f32 target_dist);

extern f32 model_combat_foot_offset_a[];
extern f32 model_combat_foot_offset_b[];
extern f32 model_stalk_speed_decay;

#endif

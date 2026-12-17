/* Model combat AI states, attack chaining, evasion, and arena boundary helpers. */
#ifndef ER_MODEL_MODEL_OPS_H
#define ER_MODEL_MODEL_OPS_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    u8 pad40[0x4C]; /* 0x40 */
    u16 state_id; /* 0x8C */
    u8 pad8E[0x12]; /* 0x8E */
} ModelBone;

typedef struct {
    ModelBone bones[24]; /* 0x000 */
} ModelSkeleton;

typedef struct {
    u8 pad00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    f32 radius; /* 0x0B0 */
    u8 padB4[0x2C]; /* 0x0B4 */
    ModelSkeleton *skeleton; /* 0x0E0 */
    u8 padE4[0x63]; /* 0x0E4 */
    u8 actor_flags; /* 0x147 */
} ModelActor;

typedef struct {
    f32 hit_pos[4]; /* 0x00 */
    f32 attacker_pos[4]; /* 0x10 */
} ModelDamageInfo;

typedef struct {
    u8 pad00[0x50]; /* 0x00 */
    f32 hit_pos[4]; /* 0x50 */
} ModelHitPayload;

typedef struct {
    s32 part_id; /* 0x00 */
    f32 offset_x; /* 0x04 */
    f32 offset_z; /* 0x08 */
} ModelHitEffectEntry;

typedef struct ModelCtrl ModelCtrl;

struct ModelCtrl {
    ModelActor *actor; /* 0x000 */
    u8 pad04[4]; /* 0x004 */
    s8 combo_step; /* 0x008 */
    u8 pad09[6]; /* 0x009 */
    s8 sub_phase; /* 0x00F */
    u8 pad10[0x5C]; /* 0x010 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[4]; /* 0x070 */
    s16 hit_counter; /* 0x074 */
    u8 pad76[0x1A]; /* 0x076 */
    f32 push_vec[4]; /* 0x090 */
    u8 padA0[0x1C]; /* 0x0A0 */
    void *prev_action; /* 0x0BC */
    u8 padC0[0x70]; /* 0x0C0 */
    f32 *target_pos; /* 0x130 */
};

s32 model_combat_on_damage(ModelCtrl *ctrl, ModelDamageInfo *damage);
s32 model_combat_can_attack(ModelCtrl *ctrl, ModelActor *target);
f32 model_combat_apply_push(ModelCtrl *ctrl, ModelActor *target, f32 scale);
f32 model_combat_step_push(ModelCtrl *ctrl, f32 scale);
void model_combat_idle(ModelCtrl *ctrl);
void model_combat_turn_to_attack(ModelCtrl *ctrl);
void model_combat_wait_attack(ModelCtrl *ctrl);
void model_combat_decide_near(ModelCtrl *ctrl);
void model_combat_decide_mid(ModelCtrl *ctrl);
void model_combat_decide_far(ModelCtrl *ctrl);
void model_combat_approach(ModelCtrl *ctrl, ModelActor *target);
void model_combat_dodge_back(ModelCtrl *ctrl, ModelActor *target);
void model_combat_dodge_right(ModelCtrl *ctrl, ModelActor *target);
void model_combat_dodge_left(ModelCtrl *ctrl, ModelActor *target);
void model_combat_lunge(ModelCtrl *ctrl, ModelActor *target);
void model_combat_slash(ModelCtrl *ctrl, ModelActor *target);
void model_combat_combo_slash(ModelCtrl *ctrl, ModelActor *target);
void model_combat_pause(ModelCtrl *ctrl);
void model_combat_update_a(ModelCtrl *ctrl);
void model_combat_update_b(ModelCtrl *ctrl);
void model_combat_on_hit(ModelCtrl *ctrl, ModelActor *target);
void model_combat_evade_check(ModelCtrl *ctrl, ModelHitPayload *hit);
void model_combat_play_idle(ModelCtrl *ctrl, s16 blend);
void model_combat_arena_push(ModelCtrl *ctrl, s32 bone_idx, f32 *offset);

extern u8 player_combat_flag[];
extern f32 model_combat_dodge_back_params[];
extern f32 model_combat_dodge_right_cfg[];
extern f32 model_combat_dodge_left_params[];
extern ModelHitEffectEntry model_hit_effect_entries[];
extern f32 model_combat_evade_min_dist;
extern f32 arena_center_pos[];
#endif

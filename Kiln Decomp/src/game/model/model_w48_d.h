/* Model combat charge attack and dodge/turn readiness helpers. */
#ifndef ER_MODEL_MODEL_W48_D_H
#define ER_MODEL_MODEL_W48_D_H

#include "common.h"

typedef struct {
    u8 pad00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 padB0[0x64]; /* 0x0B0 */
    f32 reach; /* 0x114 */
} ModelW48DActor;

typedef struct {
    u8 pad00[0x08]; /* 0x000 */
    s8 hit_flag; /* 0x008 */
    u8 pad09[0x07]; /* 0x009 */
    s32 turn_steps; /* 0x010 */
    u8 pad14[0x58]; /* 0x014 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad70[0x20]; /* 0x070 */
    f32 push_vec[4]; /* 0x090 */
    u8 padA0[0x90]; /* 0x0A0 */
    f32 *target_pos; /* 0x130 */
} ModelW48DCtrl;

void model_w48_d_charge_attack(ModelW48DCtrl *ctrl, ModelW48DActor *target);
s32 model_w48_d_can_dodge_or_turn(ModelW48DCtrl *ctrl, ModelW48DActor *target, s32 should_turn);

extern f32 player_hit_radius[];
extern f32 model_charge_attack_speed;
extern f32 model_charge_attack_vel_decay;
extern f32 model_charge_stop_speed;
extern f32 model_charge_voice_range;
#endif

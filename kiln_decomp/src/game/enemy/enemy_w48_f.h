/* Enemy orb link and caster combat AI handlers (0x001533F0 - 0x00154A6B). */
#ifndef ER_ENEMY_ENEMY_W48_F_H
#define ER_ENEMY_ENEMY_W48_F_H

#include "common.h"

typedef struct {
    u8 pad_00[0x8C]; /* 0x00 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} EnemyW48FBone;     /* 0xA0 */

typedef struct {
    EnemyW48FBone bones[16]; /* 0x000 */
} EnemyW48FModel;

typedef struct {
    u8 pad_00[0xE0];       /* 0x00 */
    EnemyW48FModel *model; /* 0xE0 */
} EnemyW48FActor;

typedef struct {
    u8 pad_00[0x4C]; /* 0x00 */
    f32 progress;    /* 0x4C */
} EnemyW48FOrbLink;

typedef struct EnemyW48FCtrl EnemyW48FCtrl;
typedef void (*EnemyW48FStepFn)(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor);

struct EnemyW48FCtrl {
    EnemyW48FActor *actor;      /* 0x000 */
    u8 pad_04[5];               /* 0x004 */
    s8 anim_sub_b;              /* 0x009 */
    u8 pad_0A[4];               /* 0x00A */
    s8 phase;                   /* 0x00E */
    u8 pad_0F;                  /* 0x00F */
    s32 life_timer;             /* 0x010 */
    u8 pad_14[0x10];            /* 0x014 */
    s32 action_timer;           /* 0x024 */
    s32 phase_timer;            /* 0x028 */
    EnemyW48FOrbLink *orb_link; /* 0x02C */
    u8 pad_30[0x3C];            /* 0x030 */
    s16 step_timer;             /* 0x06C */
    s16 step_state;             /* 0x06E */
    u8 pad_70[4];               /* 0x070 */
    s16 wait_limit;             /* 0x074 */
};

extern s32 entity_act_c_blend_channels(EnemyW48FCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(EnemyW48FCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
extern s32 entity_act_c_is_anim_finished(EnemyW48FActor *actor, s32 channel, s32 anim_id);
extern void entity_ai_reset_sub_timers(EnemyW48FCtrl *ctrl);
extern void entity_caster_attack_a(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor);
extern void entity_caster_ensure_summon(EnemyW48FCtrl *ctrl);
extern void entity_caster_idle(EnemyW48FCtrl *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_w31_d_move_forward_xz_velocity(EnemyW48FCtrl *ctrl, f32 speed, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(EnemyW48FCtrl *ctrl, void *handler);
extern f32 entity_w31_d_scale_xz_velocity_and_move(EnemyW48FCtrl *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(EnemyW48FCtrl *ctrl, f32 turn_rate);
extern EnemyW48FStepFn entity_w41_b_set_band_step_handler(EnemyW48FCtrl *ctrl, EnemyW48FStepFn fn0, EnemyW48FStepFn fn1, EnemyW48FStepFn fn2, EnemyW48FStepFn fn3, EnemyW48FStepFn fn4);
extern void entity_w44_e_set_forward_velocity(EnemyW48FCtrl *ctrl, f32 speed);
extern void *entity_w44_e_spawn_aimed_bone_spell(EnemyW48FCtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
// match: entity_play_sfx_channel_default returns s32 in retail, affecting caller register allocation
extern s32 entity_play_sfx_channel_default(EnemyW48FCtrl *ctrl, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(EnemyW48FCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);

extern f32 enemy_caster_move_blend_frames;
extern f32 enemy_caster_move_anim_speed;
extern f32 enemy_caster_move_forward_speed;
extern f32 enemy_caster_move_accel;
extern f32 enemy_caster_move_max_speed;
extern f32 enemy_caster_move_stop_drag;
extern f32 enemy_caster_attack_b_blend_frames;
extern f32 enemy_caster_attack_b_blend_speed;
extern f32 enemy_caster_attack_b_speed;
extern f32 enemy_caster_attack_b_accel;
extern f32 enemy_caster_attack_b_max_speed;
extern f32 enemy_caster_attack_b_wait_ticks;
extern f32 enemy_caster_spell_blend_frames;
extern f32 enemy_caster_spell_anim_speed;

s32 enemy_w48_f_set_linked_progress(EnemyW48FCtrl *ctrl, f32 value);
void enemy_w48_f_caster_decide(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor);
void enemy_w48_f_caster_attack_b(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor);
void enemy_w48_f_caster_spell(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor);
s32 enemy_w48_f_caster_move(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor, s32 play_intro);

#endif

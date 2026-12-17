/* Effect burst, motion, and controller helper operations. */
#ifndef ER_EFFECT_EFFECT_OPS_H
#define ER_EFFECT_EFFECT_OPS_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    u8 pad40[0x48]; /* 0x40 */
    u8 visible;     /* 0x88 */
    u8 pad89[0x17]; /* 0x89 */
} EffectBone;

typedef struct {
    EffectBone bones[16]; /* 0x000 */
} EffectModel;

typedef struct {
    u8 pad00[0x90];     /* 0x00 */
    f32 pos[4];         /* 0x90 */
    u8 padA0[0x40];     /* 0xA0 */
    EffectModel *model; /* 0xE0 */
} EffectActor;

typedef struct {
    EffectActor *actor; /* 0x000 */
    u8 pad04[0x0B];     /* 0x004 */
    s8 track_target;    /* 0x00F */
    u8 pad10[0x20];     /* 0x010 */
    f32 push_speed;     /* 0x030 */
    u8 pad34[0x0C];     /* 0x034 */
    f32 origin[3];      /* 0x040 */
    u8 pad4C[0x0E];     /* 0x04C */
    u8 flags;           /* 0x05A */
    u8 pad5B[0x11];     /* 0x05B */
    s16 step_timer;     /* 0x06C */
    s16 step_state;     /* 0x06E */
    u8 pad70[0x20];     /* 0x070 */
    f32 push_dir[4];    /* 0x090 */
    u8 padA0[0x14];     /* 0x0A0 */
    f32 burst_scale;    /* 0x0B4 */
} EffectController;

s32 effect_get_burst_count(void);
void effect_burst_trigger(EffectController *ctrl, void *target);
s32 effect_burst_run(EffectController *ctrl, void *target);
s32 effect_burst_step(EffectController *ctrl, void *target, s32 anim_id);
s32 effect_push_step_primary(EffectController *ctrl, s32 anim_base);
s32 effect_sfx_motion_primary(EffectController *ctrl, s32 anim_base);
s32 effect_motion_mask_primary(EffectController *ctrl, s32 anim_base);
s32 effect_push_and_step_motion(EffectController *ctrl, s32 anim_base, s32 part_mask);
s32 effect_sfx_and_step_motion(EffectController *ctrl, s32 anim_base, s32 part_mask);
void effect_free_voice_cb(EffectController *ctrl);
s32 effect_is_within_arena(f32 *pos);
void effect_set_origin(EffectController *ctrl, f32 *vec);
s32 effect_beam_on_trigger_a(EffectController *ctrl);
s32 effect_beam_on_trigger_b(EffectController *ctrl);
void effect_beam_recover(EffectController *ctrl);
void effect_beam_start_attack(EffectController *ctrl);
void effect_beam_set_mode(EffectController *ctrl, s32 mode);
void effect_beam_play_voice(EffectController *ctrl, s32 index, s32 param_a);
void effect_guardian_spawn(EffectController *ctrl);

extern f32 arena_center_pos[];
extern f32 effect_beam_voice_range;

#endif

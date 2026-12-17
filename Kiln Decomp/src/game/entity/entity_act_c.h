/* Entity skeletal animation playback, blending, and keyframe evaluation helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_C_H
#define ER_ENTITY_ENTITY_ACT_C_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u16 frame_time;              /* 0x00 */
    u16 duration;                /* 0x02 */
    u8 pad_04[0x0C];             /* 0x04 */
    sceVu0FVECTOR pos;           /* 0x10 */
    sceVu0FVECTOR pos_in_tan;    /* 0x20 */
    sceVu0FVECTOR pos_out_tan;   /* 0x30 */
    sceVu0FVECTOR rot;           /* 0x40 */
    sceVu0FVECTOR rot_in_tan;    /* 0x50 */
    sceVu0FVECTOR rot_out_tan;   /* 0x60 */
    u8 pad_70[0x10];             /* 0x70 */
} EntityActCKeyframe;          /* 0x80 */

typedef struct {
    u16 keyframe_count;            /* 0x00 */
    u8 pad_02[0x2E];               /* 0x02 */
    EntityActCKeyframe *keyframes; /* 0x30 */
    u8 pad_34[0x0C];               /* 0x34 */
} EntityActCBoneTrack;             /* 0x40 */

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    u32 duration;    /* 0x0C */
} EntityActCAnimClip;

typedef struct {
    EntityActCAnimClip *clips[32];    /* 0x000 */
    EntityActCBoneTrack *tracks[32];  /* 0x080 */
    u8 clip_count;                    /* 0x100 */
} EntityActCAnimBank;

typedef struct {
    u8 pad_00[0x40];     /* 0x00 */
    sceVu0FVECTOR pos;   /* 0x40 */
    sceVu0FVECTOR rot;   /* 0x50 */
    u8 pad_60[0x1C];     /* 0x60 */
    s32 keyframe_idx;    /* 0x7C */
    u8 pad_80[0x08];     /* 0x80 */
    u8 skip_anim;        /* 0x88 */
    u8 anim_id;          /* 0x89 */
    u8 channel_mask;     /* 0x8A */
    u8 pad_8B;           /* 0x8B */
    u16 frame_timer;     /* 0x8C */
    u8 pad_8E[0x12];     /* 0x8E */
} EntityActCBoneNode;    /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];               /* 0x000 */
    u16 bone_count;                /* 0x004 */
    u8 pad_06[0xDA];               /* 0x006 */
    EntityActCBoneNode *bones;     /* 0x0E0 */
    EntityActCAnimBank *anim_bank; /* 0x0E4 */
    u16 flags;                     /* 0x0E8 */
    u8 pad_EA[0x5C];               /* 0x0EA */
    u8 loop_mask;                  /* 0x146 */
    u8 active_mask;                /* 0x147 */
    u8 channel_anims[8];           /* 0x148 */
} EntityActCActor;

typedef struct {
    EntityActCActor *actor; /* 0x00 */
    u8 pad_04[0xB0];        /* 0x04 */
    f32 anim_speed;         /* 0xB4 */
} EntityActCController;

extern void entity_step_actor_anim(EntityActCActor *actor, s32 channel_mask, s32 step_delta, f32 blend_alpha);
extern s32 entity_play_actor_anim(EntityActCActor *actor, s32 channel, s32 anim_id, s32 loop);

s32 entity_act_c_get_anim_duration(EntityActCActor *actor, s32 anim_id);
void entity_act_c_set_bone_channel_mask_range(EntityActCActor *actor, s32 start_bone, s32 end_bone, s32 mask);
void entity_act_c_advance_ctrl_masked(EntityActCController *ctrl, s32 channel_mask, s32 step_delta);
void entity_act_c_advance_ctrl(EntityActCController *ctrl, s32 step_delta);
void entity_act_c_step_ctrl_masked(EntityActCController *ctrl, s32 channel_mask);
void entity_act_c_step_ctrl(EntityActCController *ctrl, void *actor);
s32 entity_act_c_seek_anim(EntityActCActor *actor, s32 channel, s32 anim_id, u32 target_time, s32 loop);
s32 entity_act_c_try_play_anim(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 loop, f32 blend_speed);
s32 entity_act_c_blend_channels(EntityActCController *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
s32 entity_act_c_blend_or_play(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 blend_speed, s32 loop);
s32 entity_act_c_step_blend_and_play(EntityActCController *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, s32 loop, f32 blend_speed);
s32 entity_act_c_is_anim_finished(EntityActCActor *actor, s32 channel, s32 anim_id);
s32 entity_act_c_blend_pose(EntityActCActor *actor, s32 channel, s32 anim_id, f32 blend_speed);

#endif

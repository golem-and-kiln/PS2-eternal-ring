/* Scripted screen fade and camera movement opcodes. */
#ifndef ER_SCRIPT_SCRIPT_CAMERA_FADE_H
#define ER_SCRIPT_SCRIPT_CAMERA_FADE_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
    u8 as_u8;
} ScriptCamOpValue;

typedef struct {
    ScriptCamOpValue value; /* 0x00 */
    s32 target;             /* 0x04 */
} ScriptCamOpSlot;

typedef struct {
    s32 active;               /* 0x00 */
    s32 pad_04;               /* 0x04 */
    ScriptCamOpSlot slots[10];/* 0x08 */
    u8 pad_58[0x2C];          /* 0x58 */
    s32 step;                 /* 0x84 */
    s32 handle;               /* 0x88 */
    s32 pad_8C;               /* 0x8C */
    s32 stall_timer;          /* 0x90 */
    f32 prev_cam_pos[3];      /* 0x94 */
} ScriptCamOpContext;

typedef struct {
    u8 pad_00[0x215]; /* 0x000 */
    s8 fade_mode;     /* 0x215 */
    s16 fade_alpha;   /* 0x216 */
    u8 fade_speed;    /* 0x218 */
} ScriptCamGameWork;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} ScriptCamView;

typedef struct {
    u8 pad_00[0x100];         /* 0x000 */
    s8 cam_active;            /* 0x100 */
    u8 cam_mode_flag;         /* 0x101 */
    u8 cam_look_active;       /* 0x102 */
    s8 cam_pitch_flag;        /* 0x103 */
    u8 pad_104[0x04];         /* 0x104 */
    f32 cam_move_speed;       /* 0x108 */
    f32 cam_turn_speed;       /* 0x10C */
    f32 cam_target_pos[4];    /* 0x110 */
    f32 cam_look_pos[4];      /* 0x120 */
    f32 cam_turn_max_speed;   /* 0x130 */
    f32 cam_turn_accel;       /* 0x134 */
    s32 cam_turn_accel_steps; /* 0x138 */
} ScriptCamRenderWork;

extern ScriptCamGameWork game_work_state;
extern ScriptCamView game_camera;
extern ScriptCamRenderWork player_render_work;
extern f32 player_cam_target_pos[4];
extern f32 script_cam_neg_zero;

extern f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
extern f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);

void script_op_fade_in(ScriptCamOpContext *cmd);
void script_op_fade_out(ScriptCamOpContext *cmd);
void script_op_move_camera(ScriptCamOpContext *cmd);

#endif

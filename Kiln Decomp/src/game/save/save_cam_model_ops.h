/* Scripted camera look/turn, extra model binding, sync wait, and model rotation opcodes. */
#ifndef ER_SAVE_SAVE_CAM_MODEL_OPS_H
#define ER_SAVE_SAVE_CAM_MODEL_OPS_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveCamOpValue;

typedef struct {
    SaveCamOpValue value; /* 0x00 */
    s32 target;           /* 0x04 */
} SaveCamOpArg;

typedef struct {
    s32 active;              /* 0x00 */
    s32 pad_04;              /* 0x04 */
    SaveCamOpArg slots[15];  /* 0x08 */
    u8 pad_80[0x04];         /* 0x80 */
    s32 step;                /* 0x84 */
    s32 settle_timer;        /* 0x88 */
    s32 stall_timer;         /* 0x8C */
    s32 elapsed_frames;      /* 0x90 */
    f32 prev_cam_rot[2];     /* 0x94 */
} SaveCamOpCmd;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} SaveCamViewCtrl;

typedef struct {
    u8 pad_00[0xF8];          /* 0x000 */
    s32 extra_model_slot;     /* 0x0F8 */
    u8 pad_FC[0x04];          /* 0x0FC */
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
    u8 pad_13C[0x24];         /* 0x13C */
    u8 extra_model_index;     /* 0x160 */
    u8 extra_model_mode;      /* 0x161 */
} SaveCamRenderCtrl;

typedef struct {
    u8 pad_00[0x214];     /* 0x000 */
    s8 clock_pause_b;     /* 0x214 */
    u8 pad_215[0x06];     /* 0x215 */
    u8 cam_anchor_flag_b; /* 0x21B */
    u8 pad_21C[0x51];     /* 0x21C */
    s8 script_sync_flag;  /* 0x26D */
} SaveCamGameCtrl;

typedef struct {
    u8 pad_00[0xA0]; /* 0x000 */
    f32 rot[4];      /* 0x0A0 */
    u8 pad_B0[0xD0]; /* 0x0B0 */
} SaveCamModelSlot;  /* 0x180 */

extern SaveCamViewCtrl game_camera;
extern SaveCamRenderCtrl player_render_work;
extern SaveCamGameCtrl game_work_state;
extern f32 player_cam_look_pos[4];
extern s32 script_extra_model_slots;
extern s32 stage_prop_model_slots;
extern f32 save_cam_neg_zero;

extern f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
extern f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
extern f32 save_ui_a_deg_to_rad(f32 deg);
extern s32 script_get_target_entity(s32 kind, s32 index);

void save_op_set_camera_look_target(SaveCamOpCmd *cmd);
void save_op_bind_extra_model_cam(SaveCamOpCmd *cmd);
void save_op_wait_sync_mode_a(SaveCamOpCmd *cmd);
void save_op_turn_camera_to_pos(SaveCamOpCmd *cmd);
void save_op_rotate_prop_x(SaveCamOpCmd *cmd);
void save_op_rotate_prop_y(SaveCamOpCmd *cmd);
void save_op_rotate_prop_z(SaveCamOpCmd *cmd);
void save_op_rotate_entity_x(SaveCamOpCmd *cmd);

#endif

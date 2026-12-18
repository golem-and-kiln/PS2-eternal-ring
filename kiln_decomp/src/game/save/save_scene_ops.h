/* Scripted clear color, screen fade, camera anchor backup, sync, and entity animation opcodes. */
#ifndef ER_SAVE_SAVE_SCENE_OPS_H
#define ER_SAVE_SAVE_SCENE_OPS_H

#include "common.h"
#include "math/vu0.h"
#include "save/save_w32_j.h"
#include <libgraph.h>

typedef union {
    s32 as_s32;
    f32 as_f32;
    u8 as_u8;
} SaveSceneOpValue;

typedef struct {
    SaveSceneOpValue value; /* 0x00 */
    s32 target;             /* 0x04 */
} SaveSceneOpSlot;

typedef struct {
    s32 active;               /* 0x00 */
    s32 pad_04;               /* 0x04 */
    SaveSceneOpSlot slots[8]; /* 0x08 */
    u8 pad_48[0x3C];          /* 0x48 */
    s32 step;                 /* 0x84 */
} SaveSceneOpCmd;

typedef struct {
    u8 pad_00[0x50]; /* 0x00 */
    s32 fog_red;     /* 0x50 */
    s32 fog_green;   /* 0x54 */
    s32 fog_blue;    /* 0x58 */
    s32 pad_5C;      /* 0x5C */
} SaveSceneFogEnv;

typedef struct {
    u8 pad_00[0x80];     /* 0x00 */
    SaveSceneFogEnv fog; /* 0x80 */
} SaveSceneStageCtrl;

typedef struct {
    u8 pad_00[0x215];    /* 0x000 */
    s8 fade_mode;        /* 0x215 */
    s16 fade_alpha;      /* 0x216 */
    u8 fade_speed;       /* 0x218 */
    u8 pad_219[0x54];    /* 0x219 */
    s8 script_sync_flag; /* 0x26D */
} SaveSceneGameCtrl;

typedef struct {
    f32 vec0[4];     /* 0x00 */
    f32 vec1[4];     /* 0x10 */
    s32 active_flag; /* 0x20 */
    u8 mode_flag;    /* 0x24 */
    u8 pad_25[0x1B]; /* 0x25 */
} SaveSceneCamAnchor;

extern f32 stage_default_clear_color[];
extern s32 stage_default_fog_rgb[];
extern f32 game_camera[];
extern sceGsDBuff game_dbuff;
extern sceGsDBuff game_dbuff_context2;
extern SaveSceneStageCtrl *stage_control;
extern SaveSceneGameCtrl game_work_state;
extern SaveSceneCamAnchor save_camera_anchor_backup;

extern s32 script_get_target_entity(s32 kind, s32 index);
extern void gfx_update_model_anim(void *entity);
extern s32 tex_ops_c_is_anim_finished(void *entity);

void save_op_set_clear_color(SaveSceneOpCmd *cmd);
void save_op_reset_clear_color(SaveSceneOpCmd *cmd);
void save_op_fade_mode4(SaveSceneOpCmd *cmd);
void save_op_fade_mode5(SaveSceneOpCmd *cmd);
void save_op_calc_camera_dist_sq(SaveSceneOpCmd *cmd);
void save_op_set_camera_anchor_backup(SaveSceneOpCmd *cmd);
void save_op_wait_sync_flag(SaveSceneOpCmd *cmd);
void save_op_step_entity_anim(SaveSceneOpCmd *cmd);

#endif

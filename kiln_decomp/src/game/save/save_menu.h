/* Scripted fog, camera, dialog, rumble, and effect event opcode handlers. */
#ifndef ER_SAVE_SAVE_MENU_H
#define ER_SAVE_SAVE_MENU_H

#include "common.h"
#include "math/vu0.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
    u16 as_u16;
    u8 as_u8;
} ScriptMenuValue;

typedef struct {
    ScriptMenuValue value; /* 0x00 */
    s32 target;            /* 0x04 */
} ScriptMenuSlot;

typedef struct {
    s32 active;              /* 0x00 */
    s32 pad_04;              /* 0x04 */
    ScriptMenuSlot slots[8]; /* 0x08 */
} ScriptMenuCmd;

typedef struct {
    u8 pad_00[0x40]; /* 0x00 */
    f32 fog_vec[2];  /* 0x40 */
    f32 fog_near;    /* 0x48 */
    f32 fog_far;     /* 0x4C */
} SaveMenuDisplayFog;

typedef struct {
    u8 pad_00[0x80];        /* 0x00 */
    SaveMenuDisplayFog fog; /* 0x80 */
} SaveMenuDisplayEnv;

typedef struct {
    u8 pad_00[0x194];  /* 0x000 */
    s32 cam_offset[4]; /* 0x194 */
    u8 pad_1A4[0x14];  /* 0x1A4 */
    u16 rumble_power;  /* 0x1B8 */
    u16 rumble_timer;  /* 0x1BA */
} SaveMenuRenderWork;

typedef struct {
    u8 pad_00[0x21A];     /* 0x000 */
    u8 cam_anchor_flag_a; /* 0x21A */
    u8 cam_anchor_flag_b; /* 0x21B */
    u8 pad_21C[0x50];     /* 0x21C */
    s8 dialog_active;     /* 0x26C */
    u8 pad_26D[0x17];     /* 0x26D */
    s8 dialog_trigger;    /* 0x284 */
    u8 pad_285[0x09];     /* 0x285 */
    u16 dialog_id;        /* 0x28E */
} SaveMenuGameWork;

typedef struct {
    f32 vec0[4];     /* 0x00 */
    f32 vec1[4];     /* 0x10 */
    s32 active_flag; /* 0x20 */
    u8 mode_flag;    /* 0x24 */
    u8 pad_25[0x1B]; /* 0x25 */
} SaveMenuCameraAnchor;

typedef struct {
    u8 pad_00[0x79];  /* 0x000 */
    u8 se_slot;       /* 0x079 */
    u8 pad_7A[0x106]; /* 0x07A */
} SaveMenuActorSlot;

extern f32 stage_default_fog_vec[];
extern SaveMenuRenderWork player_render_work;
extern u8 player_combat_flag[];
extern SaveMenuGameWork game_work_state;
extern SaveMenuCameraAnchor save_camera_anchor;
extern SaveMenuCameraAnchor save_camera_anchor_backup;
extern SaveMenuActorSlot active_actor_slots[0x40];
extern SaveMenuDisplayEnv *stage_control;

extern void core_advance_clock_to_time(s32 param0, s32 param1, s32 param2);
extern void core_sync_player_stage_ground(void);
extern void entity_add_inventory_count(s32 param0, s32 param1);
extern void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);
extern void item_act_f_close_quick_item_bar(void);
extern void *effect_w29_b_spawn_spell(s32 effect_id, f32 *pos, f32 *rot, s32 param_a, s32 param_b);

void script_op_set_fog_range(ScriptMenuCmd *cmd);
void script_op_reset_fog_range(ScriptMenuCmd *cmd);
void script_op_apply_camera_anchor(ScriptMenuCmd *cmd);
void script_op_set_actor_motion(ScriptMenuCmd *cmd);
void script_op_trigger_event_12a8c8(ScriptMenuCmd *cmd);
void script_op_trigger_event_121720(ScriptMenuCmd *cmd);
void script_op_start_dialog(ScriptMenuCmd *cmd);
void script_op_set_rumble(ScriptMenuCmd *cmd);
void script_op_stop_actor_se(ScriptMenuCmd *cmd);
void script_op_clear_camera_offset(ScriptMenuCmd *cmd);
void script_op_noop_stub(ScriptMenuCmd *cmd);
void script_op_spawn_effect(ScriptMenuCmd *cmd);

#endif

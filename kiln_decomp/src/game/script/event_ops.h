/* Script event opcode handlers and shared script VM types. */
#ifndef ER_SCRIPT_EVENT_OPS_H
#define ER_SCRIPT_EVENT_OPS_H

#include "common.h"
#include "core/game.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
    u8 as_u8;
} ScriptOpValue;

typedef struct {
    ScriptOpValue value; /* 0x00 */
    s32 target;          /* 0x04 */
} ScriptOpSlot;

typedef struct {
    s32 active;            /* 0x00 */
    s32 pad_04;            /* 0x04 */
    ScriptOpSlot slots[7]; /* 0x08 */
    u8 pad_40[0x44];       /* 0x40 */
    s32 step;              /* 0x84 */
    s32 handle;            /* 0x88 */
} ScriptOpContext;

typedef struct {
    u8 pad_00[0x08]; /* 0x00 */
    s32 target;      /* 0x08 */
} ScriptTargetRef;

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 sub_flag;     /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} ScriptEntitySub;

typedef struct {
    u8 pad_00[0xE0];          /* 0x00 */
    ScriptEntitySub *sub_arr; /* 0xE0 */
    u8 pad_e4[0x04];          /* 0xE4 */
    u16 flags;                /* 0xE8 */
    u8 pad_ea[0x96];          /* 0xEA */
} ScriptEntity;

typedef struct {
    s32 state;     /* 0x00 */
    s32 busy;      /* 0x04 */
    s32 pad_08[2]; /* 0x08 */
} ScriptExternalState;

extern f32 game_camera[];
extern u8 script_cam_rot_lock[];
extern ScriptExternalState script_external_state;
extern s32 stage_model_slots;
extern s32 stage_prop_model_slots;
extern s32 stage_actor_model_slots;
extern s32 script_extra_model_slots;
extern ScriptTargetRef *current_script_vm;

extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern s32 tex_ops_c_is_anim_finished(s32 entity);
extern void gfx_update_model_anim(s32 entity);
extern s32 gfx_blend_pose_to_anim_slot(s32 entity, u8 param, f32 amount);
extern s32 gfx_find_anim_part_index(s32 entity, s32 param);
extern void core_switch_stage_tex_bank(s32 param);
extern void Sound_FadeOutAndStopAll(void);
extern void item_start_bgm_playback(void);
extern void Sound_BeginBgmFadeOut(void);
extern void Sound_StopStream(void);
extern void Sound_StopOrFadeSeSlot(s32 param0, s32 param1);
extern void sound_ops_a_play_se_simple(s32 param0, s32 param1);
extern s32 sound_ops_a_play_se_loop(s32 param0, s32 param1);
extern s32 sound_play_se_3d_at(s32 param0, s32 param1, s32 param2, f32 param3, f32 param4, f32 param5, f32 param6);
extern s32 sound_play_se_3d_loop_at(s32 param0, s32 param1, s32 param2, f32 param3, f32 param4, f32 param5, f32 param6);
extern void sound_ops_a_set_se_pos(s32 param0, f32 param1, f32 param2, f32 param3, f32 param4);
extern void item_hud_reset_overlays(void);
extern s32 libdev_spawn_script_vm(s32 param0, s32 param1);
extern s32 script_vm_is_active(s32 handle);
extern void save_w32_j_write_target_s32(s32 *target, s32 value);

void script_op_nop(ScriptOpContext *cmd);
void script_op_wait(ScriptOpContext *cmd);
void script_op_run_async_task(ScriptOpContext *cmd);
void script_op_reset_state(ScriptOpContext *cmd);
void script_op_set_pair(ScriptOpContext *cmd);
void script_op_set_packed_pair(ScriptOpContext *cmd);
void script_op_get_packed_pair(ScriptOpContext *cmd);
void script_op_query_range_a(ScriptOpContext *cmd);
void script_op_query_range_b(ScriptOpContext *cmd);
void script_op_clear_flags(ScriptOpContext *cmd);
void script_op_set_range_params(ScriptOpContext *cmd);
void script_op_trigger_action_a(ScriptOpContext *cmd);
void script_op_trigger_action_b(ScriptOpContext *cmd);
void script_op_stop_effect(ScriptOpContext *cmd);
s32 script_get_target_entity(s32 kind, s32 index);
void script_op_stop(ScriptOpContext *cmd);
void script_op_set_entity_state(ScriptOpContext *cmd);
void script_op_wait_entity_done(ScriptOpContext *cmd);
void script_op_enable_flag(ScriptOpContext *cmd);
void script_op_disable_flag(ScriptOpContext *cmd);
void script_op_fade_color_lerp(ScriptOpContext *cmd);
void script_op_set_camera_params(ScriptOpContext *cmd);
void script_op_wait_input_mask(ScriptOpContext *cmd);
void script_op_set_entity_sub_flag(ScriptOpContext *cmd);
void script_op_move_entity_to(ScriptOpContext *cmd);

#endif

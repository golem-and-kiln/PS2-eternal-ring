/* Script-driven guard shield-throw behavior and VM/BGM/entity script opcodes. */
#ifndef ER_SCRIPT_SCRIPT_RUNTIME_H
#define ER_SCRIPT_SCRIPT_RUNTIME_H

#include "common.h"
#include "core/game.h"
#include "core/memory.h"
#include "libdev/libdev_ops.h"
#include "math/vu0.h"
#include "script/event_ops.h"
#include "script/script_behav.h"
#include "ui/ui_ops.h"

typedef struct {
    u8 pad_00[0x125]; /* 0x000 */
    u8 bgm_id;        /* 0x125 */
} ScriptStageAudioHeader;

typedef struct {
    ScriptStageAudioHeader *stage_header; /* 0x00 */
    u8 *primary_base;                     /* 0x04 */
} ScriptMemoryArenaView;

typedef struct {
    s32 active;      /* 0x00 */
    u8 pad_04[0xA0]; /* 0x04 */
} ScriptVmCmdSlot;

typedef struct {
    s16 active;                /* 0x000 */
    u8 pad_002[0x0A];          /* 0x002 */
    ScriptVmCmdSlot slots[16]; /* 0x00C */
    u8 pad_a4c[0x200];         /* 0xA4C */
} ScriptVmRuntime;

extern ScriptExternalState script_external_state;
extern s32 script_var_table_ptrs[];
extern s32 script_extra_model_slots;
extern f32 script_guard_alert_radius;

extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
// match: retail caller passes f32 yaw args before s32 timer/duration
extern s32 entity_lerp_actor_yaw(ScriptBehavCtrl *ctrl, f32 start_yaw, f32 delta_yaw, s32 timer, s32 duration);
extern s32 entity_motion_op_b540(void *ctrl, s32 anim_id, s32 flags);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ScriptBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ScriptBehavActor *actor, s32 anim_id);
extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);
extern void *entity_w41_b_set_band_step_handler(ScriptBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern s32 entity_play_sfx_channel(void *ctrl, s32 mode, f32 scale);
extern void gfx_update_model_anim(s32 entity);
extern void item_reset_bgm_driver(void);
extern void Sound_QueueBgmPack(s32 bgm_id, void *pack_header);
extern void Sound_StartStreamSlot(s32 table_row, s32 table_col);
extern void Sound_ResumeStream(void);
extern s32 sound_ops_a_remote_stream_cmd(void);
extern s32 sound_w41_i_step_load_bgm_pack(void);
extern s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);

void script_behav_guard_throw_shield(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
void script_op_wait_external_idle(ScriptOpContext *cmd);
void script_op_reset_all_vms(ScriptOpContext *cmd);
void script_op_load_bgm_by_id(ScriptOpContext *cmd);
void script_op_load_stage_bgm(ScriptOpContext *cmd);
void script_op_play_bgm_stream(ScriptOpContext *cmd);
void script_sync_var_table_ptrs(void);
void script_op_step_entity_anim(ScriptOpContext *cmd);

#endif

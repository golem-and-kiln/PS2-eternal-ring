/* Scripted entity/math opcodes and CD archive initialization/read helpers. */
#ifndef ER_SAVE_SAVE_CARD_B_H
#define ER_SAVE_SAVE_CARD_B_H

#include "common.h"
#include "save/save_ui_a.h"
#include "ui/ui_ops.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveCardBValue;

typedef struct {
    SaveCardBValue value; /* 0x00 */
    s32 target;           /* 0x04 */
} SaveCardBSlot;

typedef struct {
    s32 active;              /* 0x00 */
    s32 dst_type;            /* 0x04 */
    SaveCardBSlot slots[15]; /* 0x08 */
    f32 extra_value;         /* 0x80 */
    s32 state_flags;         /* 0x84 */
    s32 timer;               /* 0x88 */
    s32 duration;            /* 0x8C */
    s32 pad_90;              /* 0x90 */
    f32 remaining_yaw;       /* 0x94 */
    f32 step_yaw;            /* 0x98 */
    f32 target_yaw;          /* 0x9C */
} SaveCardBCmd;

typedef struct {
    u8 pad_00[0xA4]; /* 0x00 */
    f32 yaw;         /* 0xA4 */
} SaveCardBTargetEntity;

extern f32 sin_cos_table[];
extern sceCdRMode cd_archive_read_mode[];

extern void gfx_update_model_anim(s32 entity);
extern void gfx_find_nth_bone_marker_pos(s32 actor_ptr, s32 bone_id, f32 *out_pos, s32 mode);
extern s32 script_get_target_entity(s32 kind, s32 index);

void save_card_b_rotate_entity_yaw(SaveCardBCmd *cmd);
void save_card_b_get_entity_bone_pos(SaveCardBCmd *cmd);
void save_card_b_eval_sin(SaveCardBCmd *cmd);
void save_card_b_eval_cos(SaveCardBCmd *cmd);
void save_card_b_cd_init(void);
s32 save_card_b_cd_search_file(const s8 *archive_path);
void save_card_b_cd_seek_entry(s32 entry_index);
void save_card_b_cd_seek_last(void);
s32 save_card_b_cd_read_header(s32 start_sector, void *header_buf);

#endif

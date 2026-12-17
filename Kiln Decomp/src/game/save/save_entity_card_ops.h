/* Scripted entity movement/turn opcodes, CD archive reads, memory card prompts, and save packing. */
#ifndef ER_SAVE_SAVE_ENTITY_CARD_OPS_H
#define ER_SAVE_SAVE_ENTITY_CARD_OPS_H

#include "common.h"
#include "math/vu0.h"
#include "save/save_ops.h"
#include "ui/ui_ops.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveEntityCmdValue;

typedef struct {
    SaveEntityCmdValue value; /* 0x00 */
    s32 target;               /* 0x04 */
} SaveEntityCmdSlot;

typedef struct {
    s32 active;                  /* 0x00 */
    s32 dst_type;                /* 0x04 */
    SaveEntityCmdSlot slots[15]; /* 0x08 */
    f32 extra_value;             /* 0x80 */
    s32 state_flags;             /* 0x84 */
    s32 timer;                   /* 0x88 */
    s32 duration;                /* 0x8C */
    s32 pad_90;                  /* 0x90 */
    f32 remaining_yaw;           /* 0x94 */
    f32 step_yaw;                /* 0x98 */
    f32 target_yaw;              /* 0x9C */
} SaveEntityMoveCmd;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} SaveTargetActorPose;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} SaveCameraViewState;

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} SavePadButtonState;

typedef struct {
    s16 level;        /* 0x000 */
    u8 pad_02[0x28C]; /* 0x002 */
    u8 save_badge;    /* 0x28E */
    u8 pad_28F[0x271]; /* 0x28F */
} SaveIconGameStatus;

typedef struct {
    u32 words[0x80]; /* 0x000 */
} SavePackRenderMirror;

typedef struct {
    u32 head_magic; /* 0x00 */
    u8 head_flag;   /* 0x04 */
    u8 pad_05[3];   /* 0x05 */
} SaveIconSysMagic;

typedef struct {
    u32 head_magic;         /* 0x000 */
    u8 head_flag;           /* 0x004 */
    u8 pad_05;              /* 0x005 */
    s16 offs_lf;            /* 0x006 */
    u8 pad_08[4];           /* 0x008 */
    s32 trans_rate;         /* 0x00C */
    s32 bg_color[4][4];     /* 0x010 */
    f32 light_dir[3][4];    /* 0x050 */
    f32 light_color[3][4];  /* 0x080 */
    f32 ambient[4];         /* 0x0B0 */
    u8 title_name[0x44];    /* 0x0C0 */
    char icon_name[0x40];   /* 0x104 */
    char icon_copy_name[0x40]; /* 0x144 */
    char icon_del_name[0x40];  /* 0x184 */
    u8 pad_1C4[0x20C];      /* 0x1C4 */
} SaveIconSysBuffer;

extern SaveCameraViewState game_camera;
extern SavePadButtonState pad_buttons_held;
extern SaveIconGameStatus game_work_state;
extern SavePackRenderMirror player_render_work;
extern u32 game_clock_state[];
extern s32 current_stage_id;
extern u8 save_icon_sys_title_sjis[0x44];
extern const char * const save_icon_sys_filenames[3];
extern const f32 save_icon_sys_light_dirs[3][4];
extern const f32 save_icon_sys_light_colors[3][4];
extern const f32 save_icon_sys_ambient[4];
extern SaveIconSysMagic save_icon_sys_magic;

extern void gfx_update_model_anim(s32 entity);
extern s32 script_get_target_entity(s32 kind, s32 index);
extern f32 save_ui_a_deg_to_rad(f32 deg);
extern void item_w44_h_draw_footer_icons(s32 mode);
extern void item_w44_h_draw_panel_default(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 depth);
extern void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
extern void core_w44_d_sync_slot_transforms(void);

void save_op_move_entity_step(SaveEntityMoveCmd *cmd);
void save_op_move_entity_to_pos(SaveEntityMoveCmd *cmd);
void save_op_turn_entity_to_camera(SaveEntityMoveCmd *cmd);
s32 save_cd_read_entry(s32 entry_index, void *dst_buf, s32 sector_count, s32 sync_wait);
s32 save_mc_show_card_status_prompt(void);
s32 save_mc_show_no_space_prompt(void);
void save_pack_game_state_buffer(void);
void save_build_mc_icon_sys(void);

#endif

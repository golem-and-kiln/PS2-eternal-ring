/* Entity hierarchy tree linking, controller init/step, and debug viewer tools. */
#ifndef ER_ENTITY_ENTITY_TREE_STEP_DEBUG_H
#define ER_ENTITY_ENTITY_TREE_STEP_DEBUG_H

#include "common.h"
#include "input/pad.h"
#include <libvu0.h>

typedef struct EntityTreeCtrl EntityTreeCtrl;
typedef struct EntityTreeActor EntityTreeActor;

typedef void (*EntityTreeStepFn)(EntityTreeCtrl *ctrl, EntityTreeActor *actor);

typedef struct {
    u8 pad_00[0x7C];  /* 0x00 */
    s32 keyframe_idx; /* 0x7C */
    u8 pad_80[0x08];  /* 0x80 */
    u8 skip_anim;     /* 0x88 */
    u8 anim_id;       /* 0x89 */
    u8 channel_mask;  /* 0x8A */
    u8 pad_8B;        /* 0x8B */
    s16 frame_timer;  /* 0x8C */
    u8 pad_8E[0x12];  /* 0x8E */
} EntityTreeBone;     /* 0xA0 */

typedef struct {
    u8 pad_00[0x0C]; /* 0x00 */
    s32 duration;    /* 0x0C */
} EntityTreeAnimClip;

typedef struct {
    EntityTreeAnimClip *clips[32]; /* 0x000 */
    void *tracks[32];              /* 0x080 */
    u8 clip_count;                 /* 0x100 */
    u8 default_clip;               /* 0x101 */
} EntityTreeAnimBank;

typedef struct {
    f32 pos[4];         /* 0x00 */
    f32 rot[4];         /* 0x10 */
    f32 scale[4];       /* 0x20 */
    u8 pad_30[0x1C];    /* 0x30 */
    f32 range_override; /* 0x4C */
} EntityTreeSpawnParams;

typedef struct {
    f32 default_y;   /* 0x000 */
    f32 default_z;   /* 0x004 */
    u8 flags;        /* 0x008 */
    u8 pad_09[3];    /* 0x009 */
    f32 anim_speed;  /* 0x00C */
    u8 pad_10[0x192]; /* 0x010 */
    u16 max_health;  /* 0x1A2 */
} EntityTreeSpeciesSpec;

struct EntityTreeActor {
    u8 pad_00[0x04];               /* 0x000 */
    u16 bone_count;                /* 0x004 */
    u8 pad_06[0x06];               /* 0x006 */
    EntityTreeCtrl *ctrl;          /* 0x00C */
    u8 pad_10[0x80];               /* 0x010 */
    f32 pos[4];                    /* 0x090 */
    f32 rot[4];                    /* 0x0A0 */
    f32 scale[4];                  /* 0x0B0 */
    u8 pad_C0[0x20];               /* 0x0C0 */
    EntityTreeBone *bones;         /* 0x0E0 */
    EntityTreeAnimBank *anim_bank; /* 0x0E4 */
    u8 pad_E8[0x14];               /* 0x0E8 */
    EntityTreeSpawnParams *params; /* 0x0FC */
    u8 pad_100[0x14];              /* 0x100 */
    f32 extra_y;                   /* 0x114 */
    f32 extra_z;                   /* 0x118 */
    EntityTreeSpeciesSpec *spec;   /* 0x11C */
    u8 pad_120[0x26];              /* 0x120 */
    u8 loop_mask;                  /* 0x146 */
    u8 active_mask;                /* 0x147 */
    u8 channel_anims[8];           /* 0x148 */
    u8 pad_150[0x0C];              /* 0x150 */
    f32 anim_speed;                /* 0x15C */
    u8 pad_160[0x20];              /* 0x160 */
};                                 /* 0x180 */

typedef struct {
    f32 max_y;         /* 0x00 */
    f32 max_angle;     /* 0x04 */
    f32 thresholds[4]; /* 0x08 */
} EntityTreeTargetRange; /* 0x18 */

struct EntityTreeCtrl {
    EntityTreeActor *actor;           /* 0x000 */
    u16 entity_id;                    /* 0x004 */
    u8 index;                         /* 0x006 */
    u8 sub_index;                     /* 0x007 */
    union {
        u32 words[2];
        struct {
            s8 anim_play;
            s8 anim_loop;
            s8 cam_lock;
            u8 pad_0B[5];
        } viewer;
    } mode_flags;                     /* 0x008 */
    union {
        s32 words[8];
        struct {
            u8 pad_10[0x14];
            s32 menu_index;
            s32 anim_id;
            s32 anim_frame;
        } viewer;
    } scratch_regs;                   /* 0x010 */
    union {
        f32 words[8];
        struct {
            f32 offset[3];
            f32 yaw_offset;
            u8 pad_40[0x10];
        } cam_place;
        struct {
            f32 cam_pose[5];
            u8 pad_44[0x0C];
        } viewer;
    } scratch_vecs;                   /* 0x030 */
    f32 height_offset;                /* 0x050 */
    f32 max_height;                   /* 0x054 */
    u16 pad_58;                       /* 0x058 */
    u8 flags;                         /* 0x05A */
    u8 mode;                          /* 0x05B */
    u8 pad_5C[0x04];                  /* 0x05C */
    u8 hit_flag_a;                    /* 0x060 */
    u8 hit_flag_b;                    /* 0x061 */
    u8 pad_62[0x02];                  /* 0x062 */
    s16 health;                       /* 0x064 */
    s16 anim_end_frame;               /* 0x066 */
    u8 pad_68[0x04];                  /* 0x068 */
    u16 step_timer;                   /* 0x06C */
    s16 step_state;                   /* 0x06E */
    u16 prev_step_timer;              /* 0x070 */
    u16 prev_step_state;              /* 0x072 */
    s16 wait_limit;                   /* 0x074 */
    u16 status_flags;                 /* 0x076 */
    u8 pad_78;                        /* 0x078 */
    u8 voice_ids[1];                  /* 0x079 */
    u16 hit_state;                    /* 0x07A */
    u16 pad_7C;                       /* 0x07C */
    s16 skip_hit_check;               /* 0x07E */
    f32 anchor_pos[4];                /* 0x080 */
    f32 velocity[4];                  /* 0x090 */
    u8 pad_A0[0x10];                  /* 0x0A0 */
    f32 gravity;                      /* 0x0B0 */
    f32 anim_speed;                   /* 0x0B4 */
    EntityTreeStepFn step_fn;         /* 0x0B8 */
    EntityTreeStepFn prev_step_fn;    /* 0x0BC */
    EntityTreeStepFn on_update;       /* 0x0C0 */
    EntityTreeStepFn on_hit_a;        /* 0x0C4 */
    EntityTreeStepFn on_hit_b;        /* 0x0C8 */
    EntityTreeStepFn on_damage;       /* 0x0CC */
    void *on_d0;                      /* 0x0D0 */
    void *on_d4;                      /* 0x0D4 */
    void *on_d8;                      /* 0x0D8 */
    void *on_dc;                      /* 0x0DC */
    void *on_die_fx;                  /* 0x0E0 */
    f32 sight_range;                  /* 0x0E4 */
    EntityTreeCtrl *parent;           /* 0x0E8 */
    EntityTreeCtrl *child;            /* 0x0EC */
    EntityTreeCtrl *sibling;          /* 0x0F0 */
    u8 pad_F4[0x04];                  /* 0x0F4 */
    EntityTreeStepFn on_wake;         /* 0x0F8 */
    u8 pad_FC[0x0C];                  /* 0x0FC */
    s16 lock_target;                  /* 0x108 */
    u8 pad_10A[0x04];                 /* 0x10A */
    s16 freeze_timer;                 /* 0x10E */
    f32 target_a[4];                  /* 0x110 */
    f32 target_b[4];                  /* 0x120 */
    f32 *target_pos;                  /* 0x130 */
    f32 *target_rot;                  /* 0x134 */
    EntityTreeTargetRange target_range; /* 0x138 */
    u8 sfx_params[10][2];             /* 0x150 */
    void *event_fn;                   /* 0x164 */
    u8 pad_168[0x18];                 /* 0x168 */
};                                    /* 0x180 */

typedef struct {
    s32 label_id;             /* 0x00 */
    EntityTreeStepFn handler; /* 0x04 */
} EntityDebugMenuItem;        /* 0x08 */

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} EntityTreeCameraView;

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    u16 actor_count; /* 0x04 */
} EntityTreeStageCtrl;

extern EntityTreeStepFn entity_mode_step_table[];
extern EntityTreeTargetRange entity_default_target_ranges[];
extern EntityDebugMenuItem entity_debug_menu_entries[];
extern EntityTreeStepFn entity_init_step_table[];
extern f32 entity_debug_cam_offset_min;
extern f32 entity_debug_cam_offset_max;

extern EntityTreeCtrl active_actor_slots[];
extern EntityTreeStageCtrl *stage_control;
extern EntityTreeCameraView game_camera;
extern sceVu0FMATRIX identity_matrix;
extern f32 player_eye_height_offset[];
extern u32 pad_buttons_held;

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void Vector_Copy(void *dst, void *src);
extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern s32 debug_adjust_f32(u16 buttons, u16 inc_mask, u16 dec_mask, f32 *target, s32 wrap, f32 step, f32 min_val, f32 max_val);
extern s32 debug_adjust_s32(u16 buttons, u16 inc_mask, u16 dec_mask, s32 *target, s32 step, s32 min_val, s32 max_val, s32 wrap);
extern void entity_act_c_advance_ctrl(EntityTreeCtrl *ctrl, s32 step_delta);
extern void entity_act_c_step_ctrl(EntityTreeCtrl *ctrl, EntityTreeActor *actor);
extern s32 entity_act_d_is_past_anim_end(EntityTreeCtrl *ctrl, s16 frame);
extern void entity_act_e_init_health(EntityTreeCtrl *ctrl, EntityTreeActor *actor);
extern void entity_act_e_sync_entity_id(EntityTreeCtrl *ctrl, EntityTreeActor *actor);
extern s32 entity_motion_op_b540(void *slot, s32 anim_id, s32 flags);
extern s32 entity_motion_op_b5f8(void *slot, s32 anim_id, s32 blend, s32 loop);
extern s32 entity_w31_d_call_step_handler(EntityTreeCtrl *ctrl, EntityTreeStepFn handler);
extern EntityTreeStepFn entity_w31_d_get_step_handler(EntityTreeCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(EntityTreeCtrl *ctrl, EntityTreeStepFn handler);
extern f32 entity_w31_d_turn_toward_target(EntityTreeCtrl *ctrl, f32 turn_rate);
extern void effect_burst_trigger(EntityTreeCtrl *ctrl, EntityTreeActor *actor);

EntityTreeCtrl *entity_find_root_ctrl(EntityTreeCtrl *ctrl);
void entity_attach_child(EntityTreeCtrl *parent, EntityTreeCtrl *child);
void entity_init_controller(EntityTreeCtrl *ctrl, EntityTreeActor *actor, u16 entity_id);
void entity_step_controller(EntityTreeCtrl *ctrl);
void entity_debug_menu_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor);
void entity_debug_camera_place_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor);
s32 entity_sync_matching_entities(EntityTreeCtrl *ctrl);
void entity_debug_motion_viewer_step(EntityTreeCtrl *ctrl, EntityTreeActor *actor);

#endif

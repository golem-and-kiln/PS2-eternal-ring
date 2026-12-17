/* Player movement, camera look, spell casting, and weapon swing input state. */
#ifndef ER_CORE_PLAYER_INPUT_AND_ACTIONS_H
#define ER_CORE_PLAYER_INPUT_AND_ACTIONS_H

#include "common.h"
#include "input/pad.h"
#include <libvu0.h>

#define CORE_PI_HALF_SQRT2 0.7071067690849304f
#define CORE_PI_VALUE 3.1415927410125732f
#define CORE_TWO_PI_VALUE 6.2831854820251465f

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} CorePlayerInputSplitWord;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CorePlayerInputCamera;

typedef struct {
    u8 pad_00[0x90];   /* 0x000 */
    sceVu0FVECTOR pos; /* 0x090 */
    sceVu0FVECTOR rot; /* 0x0A0 */
} CorePlayerInputActorData;

typedef struct {
    sceVu0FMATRIX camera_matrix; /* 0x000 */
    u8 pad_40[0x20];             /* 0x040 */
    sceVu0FVECTOR move_vel;      /* 0x060 */
    sceVu0FVECTOR rot_vel;       /* 0x070 */
    sceVu0FVECTOR move_accel;    /* 0x080 */
    sceVu0FVECTOR rot_accel;     /* 0x090 */
    s32 strafe_ramp;             /* 0x0A0 */
    u32 pad_A4;                  /* 0x0A4 */
    s32 fwd_ramp;                /* 0x0A8 */
    u32 pad_AC;                  /* 0x0AC */
    s32 pitch_ramp;              /* 0x0B0 */
    s32 yaw_ramp;                /* 0x0B4 */
    u8 pad_B8[0x09];             /* 0x0B8 */
    u8 weapon_swing_state;       /* 0x0C1 */
    u8 pad_C2;                   /* 0x0C2 */
    u8 on_platform;              /* 0x0C3 */
    u8 move_flags;               /* 0x0C4 */
    u8 pad_C5[0x02];             /* 0x0C5 */
    u8 collision_disabled;       /* 0x0C7 */
    u8 pad_C8[0x18];             /* 0x0C8 */
    f32 height;                  /* 0x0E0 */
    f32 eye_height_offset;       /* 0x0E4 */
    f32 eye_drop_offset;         /* 0x0E8 */
    u8 pad_EC[0x10];             /* 0x0EC */
    u8 *weapon_data;             /* 0x0FC */
    u8 cam_active;               /* 0x100 */
    u8 cam_mode_flag;            /* 0x101 */
    u8 cam_look_active;          /* 0x102 */
    u8 pad_103[0x05];            /* 0x103 */
    f32 cam_move_speed;          /* 0x108 */
    f32 cam_turn_speed;          /* 0x10C */
    sceVu0FVECTOR cam_target_pos; /* 0x110 */
    sceVu0FVECTOR cam_look_pos;   /* 0x120 */
    u8 pad_130[0x10];            /* 0x130 */
    u8 weapon_hit_flags[0x20];   /* 0x140 */
    u8 pad_160[0x0C];            /* 0x160 */
    s32 input_lock_timer;        /* 0x16C */
    u16 death_seq_counter;       /* 0x170 */
    u8 equipped_weapon_id;       /* 0x172 */
    u8 pad_173;                  /* 0x173 */
    s32 move_fwd_mask;           /* 0x174 */
    s32 move_back_mask;          /* 0x178 */
    s32 turn_right_mask;         /* 0x17C */
    s32 turn_left_mask;          /* 0x180 */
    s32 strafe_left_mask;        /* 0x184 */
    s32 pitch_down_mask;         /* 0x188 */
    s32 strafe_right_mask;       /* 0x18C */
    s32 pitch_up_mask;           /* 0x190 */
    u8 pad_194[0x14];            /* 0x194 */
    s32 pad_mode;                /* 0x1A8 */
    f32 analog_scale_max;        /* 0x1AC */
    s8 recoil_flag_a;            /* 0x1B0 */
    s8 recoil_flag_b;            /* 0x1B1 */
    s16 recoil_timer;            /* 0x1B2 */
    u8 pad_1B4[0x0A];            /* 0x1B4 */
    s16 half_mp_flag;            /* 0x1BE */
} CorePlayerInputRenderWork;

typedef struct {
    u8 pad_00[0x08];        /* 0x000 */
    s16 cur_mp;             /* 0x008 */
    u8 pad_0A[0x0A];        /* 0x00A */
    s16 spell_charge_gauge; /* 0x014 */
    u16 spell_cooldown;     /* 0x016 */
    u8 pad_18[0x07];        /* 0x018 */
    u8 control_scheme;      /* 0x01F */
    u8 pad_20[0x54];        /* 0x020 */
    s8 analog_sensitivity;  /* 0x074 */
    u8 pad_75[0x19F];       /* 0x075 */
    s8 clock_pause_b;       /* 0x214 */
    u8 pad_215[0x4C];       /* 0x215 */
    u8 active_spell_slot;   /* 0x261 */
    u8 equipped_spells[10]; /* 0x262 */
    s8 pad_mode_locked;     /* 0x26C */
    u8 pad_26D[0x07];       /* 0x26D */
    s16 slow_timer;         /* 0x274 */
    u8 pad_276[0x12];       /* 0x276 */
    u32 mode_flags;         /* 0x288 */
} CorePlayerInputGameWork;

typedef struct {
    u8 pad_00[0x90];   /* 0x000 */
    sceVu0FVECTOR pos; /* 0x090 */
    sceVu0FVECTOR rot; /* 0x0A0 */
    u8 pad_B0[0xD0];   /* 0x0B0 */
} CorePlayerInputWeaponModel;

typedef struct {
    s8 zone_collision_enabled; /* 0x00 */
    u8 pad_01[0x1F];           /* 0x01 */
} CorePlayerInputStageMeta;

typedef struct {
    u8 def_idx;        /* 0x00 */
    u8 pad_01;         /* 0x01 */
    s16 mp_cost;       /* 0x02 */
    u16 cooldown;      /* 0x04 */
    u8 pad_06;         /* 0x06 */
    s8 has_tex_slots;  /* 0x07 */
    u16 flags;         /* 0x08 */
    u8 pad_0A[0x06];   /* 0x0A */
    u8 payload[0xF0];  /* 0x10 */
} CorePlayerInputSpellEntry;

typedef struct {
    u16 spell_id;         /* 0x00 */
    u8 pad_02[0x22];      /* 0x02 */
    u8 model_slot_ids[8]; /* 0x24 */
    u8 pad_2C[0x14];      /* 0x2C */
} CorePlayerInputSpellDef;

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} CorePlayerInputEntitySlot;

typedef struct {
    u8 pad_00[0x74];                    /* 0x00 */
    CorePlayerInputSpellDef *spell_def; /* 0x74 */
} CorePlayerInputSpawnedSpell;

typedef struct {
    u8 turn_left;
    u8 turn_right;
    u8 pitch_up;
    u8 pitch_down;
    u8 strafe_right;
    u8 strafe_left;
    u8 move_fwd;
    u8 move_back;
} CorePlayerInputPressures;

extern CorePlayerInputStageMeta stage_meta_table[];
extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX screen_view_matrix;
extern sceVu0FMATRIX view_proj_matrix_a;
extern sceVu0FMATRIX world_view_matrix;
extern sceVu0FMATRIX camera_eye_view_matrix;
extern CorePlayerInputCamera game_camera;
extern CorePlayerInputRenderWork player_render_work;
extern CorePlayerInputActorData player_actor_data;
extern CorePlayerInputGameWork game_work_state;
extern CorePlayerInputWeaponModel stage_model_work;
extern CorePlayerInputEntitySlot entity_model_slots[];
extern PadReport pad_report;
extern f32 pad_pressure_sensitivity_table[];
extern s32 current_stage_id;
extern CorePlayerInputSplitWord pad_buttons_held;
extern s32 pad_buttons_pressed;
extern sceVu0FVECTOR *player_weapon_hit_verts;
extern u8 *spell_entry_table;
extern u8 *spell_def_table;

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_ApplyMatrix(f32 *dst, f32 *matrix, f32 *src);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Scale(f32 *dst, f32 *src, f32 scale);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void core_w33_h_apply_platform_delta(void);
extern void core_w33_h_decay_camera_recoil(void);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void game_loop_d_sync_actor_saved_camera(void);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern void tex_ops_a_load_slot_buffers(s32 slot);
extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern void core_update_player_camera_collision(void);
extern void core_resolve_player_stage_collision(void);
extern void core_resolve_player_stage_collision_zoned(void);

extern void gfx_sync_model_tex_vram_bank(CorePlayerInputEntitySlot *slot);
extern void gfx_find_nth_bone_marker_pos(void *model, s32 bone_id, f32 *out_pos, s32 mode);
extern f32 core_step_angle_yaw_towards(f32 *src_pos, f32 *dst_pos, f32 current_yaw, f32 max_step);
extern f32 core_step_angle_pitch_towards(f32 *src_pos, f32 *dst_pos, f32 current_pitch, f32 max_step);
extern void core_step_player_surface_fx(void);
extern void core_update_player_weapon_swing(void);
extern void item_hud_open_quick_item_bar(void);

void core_update_player_input(void);

#endif

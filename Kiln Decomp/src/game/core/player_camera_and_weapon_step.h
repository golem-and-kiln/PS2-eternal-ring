/* Camera angle stepping, debug free-camera, player step/bob, and weapon swing update. */
#ifndef ER_CORE_PLAYER_CAMERA_AND_WEAPON_STEP_H
#define ER_CORE_PLAYER_CAMERA_AND_WEAPON_STEP_H

#include "common.h"
#include "input/pad.h"
#include <libvu0.h>

#define CORE_CAM_PI_VALUE 3.1415927410125732f
#define CORE_CAM_TWO_PI_VALUE 6.2831854820251465f
#define CORE_CAM_DIAG_INV_SQRT2 0.7071067690849304f

typedef union {
    u32 raw;
    struct {
        u16 low;
        u16 high;
    } parts;
} CoreCamWeaponSplitWord;

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} CoreCamWeaponCamera;

typedef struct {
    u8 pad_00[0x03];       /* 0x00 */
    u8 bone_id;            /* 0x03 */
    s16 swing_start_frame; /* 0x04 */
    s16 swing_end_frame;   /* 0x06 */
} CoreCamWeaponAttackSpec;

typedef struct {
    sceVu0FMATRIX camera_matrix;        /* 0x000 */
    u8 pad_40[0x20];                    /* 0x040 */
    sceVu0FVECTOR move_vel;             /* 0x060 */
    sceVu0FVECTOR rot_vel;              /* 0x070 */
    sceVu0FVECTOR move_accel;           /* 0x080 */
    sceVu0FVECTOR rot_accel;            /* 0x090 */
    s32 strafe_ramp;                    /* 0x0A0 */
    u32 pad_A4;                         /* 0x0A4 */
    s32 fwd_ramp;                       /* 0x0A8 */
    u32 pad_AC;                         /* 0x0AC */
    s32 pitch_ramp;                     /* 0x0B0 */
    s32 yaw_ramp;                       /* 0x0B4 */
    u8 pad_B8[0x09];                    /* 0x0B8 */
    u8 weapon_swing_state;              /* 0x0C1 */
    u8 pad_C2[0x02];                    /* 0x0C2 */
    u8 move_flags;                      /* 0x0C4 */
    u8 step_up_active;                  /* 0x0C5 */
    u8 step_down_active;                /* 0x0C6 */
    u8 pad_C7;                          /* 0x0C7 */
    s16 head_bob_phase;                 /* 0x0C8 */
    u8 pad_CA[0x02];                    /* 0x0CA */
    s16 step_up_timer;                  /* 0x0CC */
    s16 step_down_timer;                /* 0x0CE */
    u8 pad_D0[0x10];                    /* 0x0D0 */
    f32 height;                         /* 0x0E0 */
    f32 eye_height_offset;              /* 0x0E4 */
    f32 eye_drop_offset;                /* 0x0E8 */
    f32 target_floor_y;                 /* 0x0EC */
    u8 pad_F0[0x0C];                    /* 0x0F0 */
    CoreCamWeaponAttackSpec *attack_data; /* 0x0FC */
    u8 cam_active;                      /* 0x100 */
    u8 cam_mode_flag;                   /* 0x101 */
    u8 pad_102;                         /* 0x102 */
    u8 head_bob_locked;                 /* 0x103 */
    u32 pad_104;                        /* 0x104 */
    f32 cam_move_speed;                 /* 0x108 */
    f32 cam_turn_speed;                 /* 0x10C */
    sceVu0FVECTOR cam_target_pos;       /* 0x110 */
    u8 pad_120[0x20];                   /* 0x120 */
    u8 weapon_hit_flags[0x20];          /* 0x140 */
} CoreCamWeaponRenderWork;

typedef struct {
    u8 pad_00[0x220];          /* 0x000 */
    u8 spell_power_buf[0x62];  /* 0x220 */
    u16 hazard_saved_hp;       /* 0x282 */
    u8 pad_284;                /* 0x284 */
    s8 exp_step_counter;       /* 0x285 */
    u8 pad_286[0x02];          /* 0x286 */
    u32 mode_flags;            /* 0x288 */
} CoreCamWeaponGameWork;

typedef struct {
    u8 pad_00[0x102]; /* 0x000 */
    u16 frame_idx;    /* 0x102 */
} CoreCamWeaponAnimState;

typedef struct {
    sceVu0FMATRIX mat; /* 0x00 */
    u8 pad_40[0x60];   /* 0x40 */
} CoreCamWeaponPartNode;

typedef struct {
    u8 pad_00[0x04];                 /* 0x000 */
    u16 part_count;                  /* 0x004 */
    u8 pad_06[0x4A];                 /* 0x006 */
    sceVu0FMATRIX world_mat;         /* 0x050 */
    u8 pad_90[0x50];                 /* 0x090 */
    CoreCamWeaponPartNode *part_nodes; /* 0x0E0 */
    CoreCamWeaponAnimState *anim;    /* 0x0E4 */
    u32 pad_E8;                      /* 0x0E8 */
    u8 *omd_packet_end;              /* 0x0EC */
} CoreCamWeaponModelSlot;

typedef struct {
    f32 pos_a[3]; /* 0x00 */
    f32 pos_b[3]; /* 0x0C */
} CoreCamWeaponParticleExtra;

extern sceVu0FMATRIX identity_matrix;
extern sceVu0FMATRIX screen_view_matrix;
extern sceVu0FMATRIX view_proj_matrix_a;
extern sceVu0FMATRIX world_view_matrix;
extern CoreCamWeaponCamera game_camera;
extern CoreCamWeaponRenderWork player_render_work;
extern CoreCamWeaponGameWork game_work_state;
extern CoreCamWeaponModelSlot stage_model_work;
extern CoreCamWeaponParticleExtra effect_particle_extra;
extern CoreCamWeaponSplitWord pad_buttons_held;
extern sceVu0FVECTOR *player_weapon_hit_verts;
extern s8 head_bob_enabled;
extern u8 script_cam_rot_lock[];
extern f32 camera_yaw_zero_threshold;
extern f32 camera_pitch_zero_threshold;

extern f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
extern f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_ApplyMatrix(void *dst, void *matrix, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void LightMatrix_BuildScaled(CoreCamWeaponModelSlot *params, sceVu0FMATRIX out_light, sceVu0FMATRIX out_color);
extern void ModelXform_BuildInstanceMatrix(CoreCamWeaponModelSlot *inst);
extern void ModelXform_BuildPartMatrix(void *unused, CoreCamWeaponPartNode *part, sceVu0FMATRIX out_mat);
extern void *effect_w29_b_spawn_spell(s16 spell_id, f32 *pos, f32 *rot, s32 kind, u32 flags);
extern void game_loop_a_send_vif1_light_packet(void *call_addr, sceVu0FMATRIX *view_mat, sceVu0FMATRIX light_mat,
                                               sceVu0FMATRIX color_mat);
extern s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
extern s32 tex_ops_c_is_anim_finished(CoreCamWeaponModelSlot *model);
extern void libdev_add_player_exp(s32 exp_gain, s32 play_se);
extern void core_propagate_part_matrix(void *part);
extern void gfx_find_nth_bone_marker_pos(void *model, s32 bone_id, f32 *out_pos, s32 skip_count);
extern void gfx_bind_omd_part_matrices(CoreCamWeaponModelSlot *inst);
extern void gfx_update_model_anim(CoreCamWeaponModelSlot *inst);
extern void core_check_player_sword_hits(CoreCamWeaponModelSlot *model, s32 hit_mode);

f32 core_step_angle_yaw_towards(f32 *src_pos, f32 *dst_pos, f32 current_yaw, f32 max_step);
f32 core_step_angle_pitch_towards(f32 *src_pos, f32 *dst_pos, f32 current_pitch, f32 max_step);
void core_update_debug_free_camera(void);
void core_step_player_surface_fx(void);
void core_step_player_up(void);
void core_step_player_down(void);
void core_update_player_weapon_swing(void);

#endif

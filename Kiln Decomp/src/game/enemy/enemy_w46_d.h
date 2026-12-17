/* Wyvern takeoff/breath steps and enemy debug menu runner (0x00156B60 - 0x00156E03, 0x001575D8 - 0x001576C3, 0x00157B08 - 0x00157B4F). */
#ifndef ER_ENEMY_ENEMY_W46_D_H
#define ER_ENEMY_ENEMY_W46_D_H

#include "common.h"
#include <libvu0.h>
#include "math/vu0.h"

typedef struct {
    f32 mat[4][4];    /* 0x00 (row 3 at 0x30 is world pos) */
    f32 local_pos[4]; /* 0x40 */
    u8 pad_50[0x3C];  /* 0x50 */
    u16 state_id;     /* 0x8C */
    u8 pad_8E[0x12];  /* 0x8E */
} EnemyW46DBone;

typedef struct {
    EnemyW46DBone bones[41];
} EnemyW46DModel;

typedef struct {
    u8 pad_00[0xE0];       /* 0x000 */
    EnemyW46DModel *model; /* 0x0E0 */
    u8 pad_E4[0x38];       /* 0x0E4 */
    s32 user_data;         /* 0x11C */
} EnemyW46DActor;

typedef struct {
    EnemyW46DActor *actor; /* 0x000 */
    u8 pad_04[0x0A];       /* 0x004 */
    s8 phase;              /* 0x00E */
    s8 track_target;       /* 0x00F */
    u8 pad_10[0x18];       /* 0x010 */
    s32 phase_timer;       /* 0x028 */
    u8 pad_2C[0x18];       /* 0x02C */
    f32 speed_scale;       /* 0x044 */
    u8 pad_48[0x24];       /* 0x048 */
    s16 step_timer;        /* 0x06C */
    s16 step_state;        /* 0x06E */
} EnemyW46DCtrl;

typedef struct EnemyW46DDebugMenu EnemyW46DDebugMenu;
typedef s32 (*EnemyW46DDebugRunFn)(EnemyW46DDebugMenu *menu, EnemyW46DCtrl *ctrl, s32 user_data,
                                   EnemyW46DActor *actor);

struct EnemyW46DDebugMenu {
    EnemyW46DDebugRunFn handler; /* 0x00 */
    s32 initialized;             /* 0x04 */
    s32 counter;                 /* 0x08 */
    s32 selected;                /* 0x0C */
};

extern void enemy_wyvern_set_action(EnemyW46DCtrl *ctrl, void *action_fn);
extern s32 entity_act_c_blend_channels(EnemyW46DCtrl *ctrl, u32 channel_mask, s32 anim_id, s32 timer, s16 blend,
                                        s32 loop, f32 blend_speed);
extern s32 entity_act_c_blend_or_play(EnemyW46DCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend,
                                      f32 blend_speed, s32 loop);
extern void entity_act_e_deactivate(EnemyW46DCtrl *ctrl);
extern void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);
extern s32 entity_motion_op_ba30(EnemyW46DActor *actor, s32 anim_id);
extern void *entity_w30_e_spawn_spell_dir(EnemyW46DCtrl *ctrl, u16 effect_id, s32 attack_idx, f32 *pos, f32 *dir);
extern s32 entity_play_sfx_channel(EnemyW46DCtrl *ctrl, s32 mode, f32 scale);

extern void enemy_w40_g_update_wing_aim(EnemyW46DCtrl *ctrl);
extern void enemy_wyvern_action_hover(EnemyW46DCtrl *ctrl);

extern f32 enemy_wyvern_tail_pitch_deg;
extern f32 enemy_wyvern_breath_pitch_scale;
extern f32 enemy_wyvern_breath_offset_y;
extern f32 enemy_wyvern_breath_offset_z;
extern EnemyW46DDebugMenu enemy_debug_menu;

void enemy_w46_d_wyvern_takeoff_step(EnemyW46DCtrl *ctrl, EnemyW46DActor *actor);
void enemy_w46_d_wyvern_action_takeoff(EnemyW46DCtrl *ctrl);
void enemy_w46_d_wyvern_spawn_breath(EnemyW46DCtrl *ctrl, EnemyW46DActor *actor);
void enemy_w46_d_debug_menu_run(EnemyW46DCtrl *ctrl);

#endif

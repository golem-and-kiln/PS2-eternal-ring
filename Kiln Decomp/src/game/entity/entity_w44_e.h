/* Entity aimed bone effect, local velocity transforms, and fall death. */
#ifndef ER_ENTITY_ENTITY_W44_E_H
#define ER_ENTITY_ENTITY_W44_E_H

#include "common.h"

typedef struct {
    u8 pad_00[0x50];     /* 0x000 */
    f32 world_mat[4][4]; /* 0x050 */
    f32 pos[4];          /* 0x090 */
    f32 rot[4];          /* 0x0A0 */
    f32 scale[4];        /* 0x0B0 */
} EntityW44EActor;

typedef struct {
    EntityW44EActor *actor; /* 0x000 */
    u8 pad_04[0x6A];        /* 0x004 */
    s16 step_state;         /* 0x06E */
    u8 pad_70[0x20];        /* 0x070 */
    f32 velocity[4];        /* 0x090 */
    u8 pad_A0[0x10];        /* 0x0A0 */
    f32 vel_y_step;         /* 0x0B0 */
} EntityW44ECtrl;

extern void Vector_ApplyMatrix(f32 *dst, void *matrix, f32 *src);
extern void entity_ctrl_calc_aim_angles(EntityW44ECtrl *ctrl, f32 *out_angles, f32 *from_pos);
extern void entity_w31_a_build_actor_view_matrix(EntityW44EActor *actor);
extern void entity_free_voice(EntityW44ECtrl *ctrl, s32 stop_flag);
extern s32 entity_play_sfx_1c6(EntityW44ECtrl *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern s32 entity_ctrl_apply_vertical_step(EntityW44ECtrl *ctrl, f32 delta_y);
extern void entity_act_e_deactivate(EntityW44ECtrl *ctrl);
extern void gfx_find_bone_marker_pos(EntityW44EActor *actor, s32 bone_idx, f32 *out_pos);
extern void *entity_spawn_actor_spell(EntityW44ECtrl *ctrl, s32 effect_id, s32 attack_idx, f32 *pos, f32 *rot);

void *entity_w44_e_spawn_aimed_bone_spell(EntityW44ECtrl *ctrl, u16 effect_id, s32 attack_idx, s32 bone_idx);
void entity_w44_e_set_local_velocity(EntityW44ECtrl *ctrl, f32 *local_vel);
void entity_w44_e_set_forward_velocity(EntityW44ECtrl *ctrl, f32 speed);
void entity_w44_e_set_strafe_velocity(EntityW44ECtrl *ctrl, f32 vel_x, f32 vel_z);
void entity_w44_e_death_fall(EntityW44ECtrl *ctrl, EntityW44EActor *actor);

#endif

/* Scripted entity rotation, particle parameter/spawn, and camera aim opcodes. */
#ifndef ER_SAVE_SAVE_PARTICLE_CAM_OPS_H
#define ER_SAVE_SAVE_PARTICLE_CAM_OPS_H

#include "common.h"

typedef union {
    s32 as_s32;
    f32 as_f32;
} SaveParticleCamValue;

typedef struct {
    SaveParticleCamValue value; /* 0x00 */
    s32 target;                 /* 0x04 */
} SaveParticleCamSlot;

typedef struct {
    s32 active;                    /* 0x00 */
    s32 dst_type;                  /* 0x04 */
    SaveParticleCamSlot slots[15]; /* 0x08 */
    SaveParticleCamValue extra;    /* 0x80 */
    s32 state_flags;               /* 0x84 */
    s32 timer;                     /* 0x88 */
    s32 duration;                  /* 0x8C */
    s32 pad_90;                    /* 0x90 */
    f32 step_pitch;                /* 0x94 */
    f32 step_yaw;                  /* 0x98 */
    f32 target_pitch;              /* 0x9C */
    f32 target_yaw;                /* 0xA0 */
} SaveParticleCamCmd;

typedef struct {
    s32 values[8];
} SaveParticleIntConfig;

typedef struct {
    f32 values[8];
} SaveParticleFloatConfig;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} SaveCameraViewPose;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} SaveTargetEntityPose;

extern SaveParticleIntConfig effect_particle_params;
extern SaveParticleFloatConfig effect_particle_extra;
extern SaveCameraViewPose game_camera;

extern f32 save_ui_a_deg_to_rad(f32 deg);
extern s32 script_get_target_entity(s32 kind, s32 index);
extern void *effect_spawn_particle(s32 type_a, s32 type_b, f32 *pos, f32 *vel, void *scale, void *color);

void save_op_rotate_entity_y(SaveParticleCamCmd *cmd);
void save_op_rotate_entity_z(SaveParticleCamCmd *cmd);
void save_op_spawn_particle(SaveParticleCamCmd *cmd);
void save_op_set_particle_params(SaveParticleCamCmd *cmd);
void save_op_aim_camera_at_entity(SaveParticleCamCmd *cmd);
s32 save_init_camera_aim(SaveParticleCamCmd *cmd, f32 delta_x, f32 delta_y, f32 delta_z);
void save_step_camera_aim(SaveParticleCamCmd *cmd);
f32 save_calc_camera_aim_dist_sq(SaveParticleCamCmd *cmd);

#endif

/* Colossus slam/bone FX, hover knockback/pitch, and sentry attack step handlers. */
#ifndef ER_MAP_MAP_W47_J_H
#define ER_MAP_MAP_W47_J_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id; /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW47JBone;

typedef struct {
    MapW47JBone bones[32]; /* 0x0000 */
} MapW47JModel;

typedef struct {
    u8 pad_00[0x90]; /* 0x000 */
    f32 pos[4]; /* 0x090 */
    f32 rot[4]; /* 0x0A0 */
    u8 pad_B0[0x30]; /* 0x0B0 */
    MapW47JModel *model; /* 0x0E0 */
    u8 pad_E4[0x4C]; /* 0x0E4 */
    f32 engage_range; /* 0x130 */
} MapW47JActor;

typedef struct {
    u8 pad_00[0x04]; /* 0x00 */
    s32 fade; /* 0x04 */
    u8 pad_08[0x18]; /* 0x08 */
} MapW47JParticleParams;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4]; /* 0x10 */
} MapW47JFxPos;

typedef struct {
    u8 pad_00[0x18]; /* 0x00 */
    MapW47JFxPos *pos_ref; /* 0x18 */
} MapW47JFxHandle;

typedef struct {
    MapW47JActor *actor; /* 0x000 */
    u8 pad_04[0x3C]; /* 0x004 */
    f32 pitch; /* 0x040 */
    u8 pad_44[0x08]; /* 0x044 */
    f32 move_speed; /* 0x04C */
    u8 pad_50[0x1C]; /* 0x050 */
    s16 step_timer; /* 0x06C */
    s16 step_state; /* 0x06E */
    u8 pad_70[0x04]; /* 0x070 */
    u16 wait_timer; /* 0x074 */
} MapW47JCtrl;

void map_w47_j_colossus_slam_attack(MapW47JCtrl *ctrl, MapW47JActor *actor);
void map_w47_j_colossus_update_bone_fx(MapW47JActor *actor, MapW47JFxHandle **fx_slot, s32 bone_index, f32 *offset);
f32 map_w47_j_hover_knockback_step(MapW47JCtrl *ctrl, MapW47JActor *actor);
void map_w47_j_hover_ease_pitch(MapW47JCtrl *ctrl, f32 target_y, f32 rate);
void map_w47_j_sentry_action_attack(MapW47JCtrl *ctrl, MapW47JActor *actor);

extern MapW47JParticleParams effect_particle_params;
extern f32 hover_knockback_speed_step;
extern f32 hover_knockback_max_speed;
extern f32 map_sentry_attack_fx_param;
extern f32 sentry_attack_shockwave_scale;
extern f32 map_sentry_attack_fx_scale_b;

#endif

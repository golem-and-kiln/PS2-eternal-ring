/* Colossus melee attack, core beam attack, and hover wait states (0x00143790 - 0x00143CFB). */
#ifndef MAP_W37_D_H
#define MAP_W37_D_H

#include "common.h"

typedef struct {
    f32 mat[4][4]; /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    f32 bone_euler[4]; /* 0x50 */
    u8 pad60[0x28]; /* 0x60 */
    u8 visible; /* 0x88 */
    u8 pad89[3]; /* 0x89 */
    u16 state_id; /* 0x8C */
    u8 pad8E[0x12]; /* 0x8E */
} MapW37DBone;

typedef struct {
    MapW37DBone bones[16]; /* 0x0000 */
} MapW37DModel;

typedef struct {
    u8 pad00[0x90]; /* 0x00 */
    f32 pos[4]; /* 0x90 */
    f32 rot[4]; /* 0xA0 */
    u8 padB0[0x30]; /* 0xB0 */
    MapW37DModel *model; /* 0xE0 */
} MapW37DActor;

typedef struct {
    MapW37DActor *actor; /* 0x00 */
    u8 pad04[4]; /* 0x04 */
    s8 hit_flag; /* 0x08 */
    u8 pad09[7]; /* 0x09 */
    s32 action_timer; /* 0x10 */
    s32 shot_timer; /* 0x14 */
    u8 pad18[0x18]; /* 0x18 */
    f32 aim_yaw; /* 0x30 */
    u8 pad34[0x38]; /* 0x34 */
    s16 step_timer; /* 0x6C */
    s16 step_state; /* 0x6E */
    u8 pad70[4]; /* 0x70 */
    u16 wait_timer; /* 0x74 */
} MapW37DCtrl;

void map_w37_d_colossus_melee_attack(MapW37DCtrl *ctrl, MapW37DActor *actor);
void map_w37_d_colossus_beam_attack(MapW37DCtrl *ctrl, MapW37DActor *actor);
void map_w37_d_colossus_hover_wait(MapW37DCtrl *ctrl);

extern f32 colossus_beam_aim_max_yaw_deg;

#endif

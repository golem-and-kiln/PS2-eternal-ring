/* Map W46 F flyer swoop and stalker leap behaviors. */
#ifndef ER_MAP_MAP_W46_F_H
#define ER_MAP_MAP_W46_F_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW46FBone;

typedef struct {
    MapW46FBone bones[32]; /* 0x00 */
} MapW46FModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x00 */
    f32 pos[4];          /* 0x90 */
    f32 rot[4];          /* 0xA0 */
    u8 pad_B0[0x30];     /* 0xB0 */
    MapW46FModel *model; /* 0xE0 */
} MapW46FActor;

typedef struct {
    MapW46FActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 part_flag;        /* 0x008 */
    u8 pad_09[0x07];     /* 0x009 */
    s32 action_timer;    /* 0x010 */
    u8 pad_14[0x1C];     /* 0x014 */
    f32 move_rate;       /* 0x030 */
    u8 pad_34[0x20];     /* 0x034 */
    f32 jump_height;     /* 0x054 */
    u8 pad_58[0x14];     /* 0x058 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x10];     /* 0x070 */
    f32 home_pos[4];     /* 0x080 */
    f32 vel[4];          /* 0x090 */
    u8 pad_A0[0x10];     /* 0x0A0 */
    f32 gravity;         /* 0x0B0 */
    u8 pad_B4[0x08];     /* 0x0B4 */
    void *step_handler;  /* 0x0BC */
    u8 pad_C0[0x70];     /* 0x0C0 */
    f32 *target_pos;     /* 0x130 */
    f32 *target_rot;     /* 0x134 */
} MapW46FCtrl;

void map_w46_f_patrol_swoop(MapW46FCtrl *ctrl, MapW46FActor *actor);
void map_w46_f_calc_swoop_arc(MapW46FCtrl *ctrl);
void map_w46_f_leap_approach(MapW46FCtrl *ctrl, MapW46FActor *actor);
void map_w46_f_calc_leap_vel(MapW46FCtrl *ctrl);

extern f32 map_zone_b_swoop_forward_speed;
extern f32 map_zone_b_swoop_home_turn_deg;
extern f32 map_w46_f_swoop_turn_decay;
extern f32 map_patrol_min_turn_deg;
extern f32 map_swoop_patrol_turn_max_deg;
extern f32 map_swoop_arc_init_speed_y;
extern f32 map_swoop_target_lead_dist;
extern f32 map_flyer_swoop_gravity;
extern f32 map_stalker_leap_init_vel_y;
extern f32 enemy_leap_gravity;
extern f32 map_w46_f_leap_blend_frames;
extern f32 map_stalker_leap_trigger_ticks;
extern f32 map_w46_f_leap_sfx_frame_a;
extern f32 map_leap_sfx_bone_state_b;

#endif

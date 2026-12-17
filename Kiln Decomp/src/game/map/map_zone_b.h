/* Map zone B creature jump, bone-aim, and patrol/attack state handlers. */
#ifndef ER_MAP_MAP_ZONE_B_H
#define ER_MAP_MAP_ZONE_B_H

#include "common.h"

typedef struct {
    f32 mat[4][4];  /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;   /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapZoneBBone;

typedef struct {
    MapZoneBBone bones[32]; /* 0x00 */
} MapZoneBModel;

typedef struct {
    u8 pad_00[0x90];      /* 0x00 */
    f32 pos[4];           /* 0x90 */
    f32 rot[4];           /* 0xA0 */
    u8 pad_B0[0x30];      /* 0xB0 */
    MapZoneBModel *model; /* 0xE0 */
} MapZoneBActor;

typedef struct {
    u8 pad_00[0x08];    /* 0x00 */
    s8 part_flag;       /* 0x08 */
    u8 pad_09[0x04];    /* 0x09 */
    s8 active_flag;     /* 0x0D */
    u8 pad_0E[0x02];    /* 0x0E */
    s32 action_timer;   /* 0x10 */
    u8 pad_14[0x0C];    /* 0x14 */
    s32 anim_a;         /* 0x20 */
    s32 anim_b;         /* 0x24 */
    s32 mode;           /* 0x28 */
    s32 mode_timer;     /* 0x2C */
    u8 pad_30[0x18];    /* 0x30 */
    f32 min_dist;       /* 0x48 */
    f32 move_speed;     /* 0x4C */
    u8 pad_50[0x0A];    /* 0x50 */
    u8 state_flags;     /* 0x5A */
    u8 pad_5B[0x11];    /* 0x5B */
    s16 step_timer;     /* 0x6C */
    s16 step_state;     /* 0x6E */
    u8 pad_70[0x04];    /* 0x70 */
    s16 wait_timer;     /* 0x74 */
    u8 pad_76[0x1A];    /* 0x76 */
    f32 vel[4];         /* 0x90 */
    u8 pad_A0[0x10];    /* 0xA0 */
    f32 gravity;        /* 0xB0 */
    u8 pad_B4[0x0C];    /* 0xB4 */
    void *on_cleanup;   /* 0xC0 */
    void *on_hit_a;     /* 0xC4 */
    void *on_hit_b;     /* 0xC8 */
    u8 pad_CC[0x2C];    /* 0xCC */
    void *on_extra;     /* 0xF8 */
    u8 pad_FC[0x34];    /* 0xFC */
    f32 *target_pos;    /* 0x130 */
} MapZoneBCtrl;

void map_zone_b_on_hit(MapZoneBCtrl *ctrl);
void map_zone_b_on_die(MapZoneBCtrl *ctrl, void *target);
s32 map_zone_b_play_idle_motion(MapZoneBCtrl *ctrl);
void map_zone_b_set_jump_params(MapZoneBCtrl *ctrl, f32 speed, f32 min_dist, s32 use_alt);
void map_zone_b_spawn_jump_fx_a(MapZoneBCtrl *ctrl, MapZoneBActor *actor, s32 bone_state);
void map_zone_b_aim_head_bones(MapZoneBCtrl *ctrl, MapZoneBActor *actor);
s32 map_zone_b_dispatch_enter_a(MapZoneBCtrl *ctrl);
void map_zone_b_init_b(MapZoneBCtrl *ctrl);
void map_zone_b_action_idle_b(MapZoneBCtrl *ctrl);
void map_zone_b_action_attack_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor);
void map_zone_b_action_swoop_b(MapZoneBCtrl *ctrl, MapZoneBActor *actor);

extern u8 map_zone_b_head_aim_limits[];
extern u8 map_zone_b_head_aim_limits_b[];
extern f32 map_zone_b_neck_aim_rate;
extern f32 guardian_head_aim_rate_b;
extern f32 map_zone_b_swoop_blend_frames;

#endif

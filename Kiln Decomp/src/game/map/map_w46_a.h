/* Map enemy strafe, flyer, stalker, beholder, and sentry state helpers. */
#ifndef ER_MAP_MAP_W46_A_H
#define ER_MAP_MAP_W46_A_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x48]; /* 0x40 */
    u8 visible;      /* 0x88 */
    u8 pad_89[0x03]; /* 0x89 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW46ABone;       /* 0xA0 */

typedef struct {
    MapW46ABone bones[16]; /* 0x000 */
} MapW46AModel;

typedef struct {
    u8 pad_00[0x20];   /* 0x00 */
    f32 base_scale[4]; /* 0x20 */
} MapW46AActorInfo;

typedef struct {
    u8 pad_00[0x90];         /* 0x000 */
    f32 pos[4];              /* 0x090 */
    f32 rot[4];              /* 0x0A0 */
    f32 scale[4];            /* 0x0B0 */
    u8 pad_C0[0x20];         /* 0x0C0 */
    MapW46AModel *model;     /* 0x0E0 */
    u8 pad_E4[0x18];         /* 0x0E4 */
    MapW46AActorInfo *info;  /* 0x0FC */
} MapW46AActor;

typedef struct {
    MapW46AActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 anim_sub;         /* 0x008 */
    u8 pad_09[0x05];     /* 0x009 */
    s8 phase_a;          /* 0x00E */
    u8 pad_0F[0x19];     /* 0x00F */
    s32 move_mode;       /* 0x028 */
    s32 move_timer;      /* 0x02C */
    u8 pad_30[0x08];     /* 0x030 */
    f32 hover_accel_x;   /* 0x038 */
    f32 hover_lift;      /* 0x03C */
    f32 hover_accel_y;   /* 0x040 */
    f32 hover_turn_limit;/* 0x044 */
    f32 hover_vel_x;     /* 0x048 */
    f32 hover_vel_y;     /* 0x04C */
    u8 pad_50[0x0A];     /* 0x050 */
    u8 flags;            /* 0x05A */
    u8 pad_5B[0x11];     /* 0x05B */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x04];     /* 0x070 */
    s16 wait_limit;      /* 0x074 */
    u8 pad_76[0x1A];     /* 0x076 */
    f32 velocity[4];     /* 0x090 */
    u8 pad_A0[0x20];     /* 0x0A0 */
    void *on_update;     /* 0x0C0 */
    void *on_hit_a;      /* 0x0C4 */
    void *on_hit_b;      /* 0x0C8 */
    void *on_damage;     /* 0x0CC */
    u8 pad_D0[0x10];     /* 0x0D0 */
    void *on_die_fx;     /* 0x0E0 */
    u8 pad_E4[0x14];     /* 0x0E4 */
    void *on_wake;       /* 0x0F8 */
    u8 pad_FC[0x34];     /* 0x0FC */
    f32 *target_pos;     /* 0x130 */
    u8 pad_134[0x20];    /* 0x134 */
    s8 sub_param;        /* 0x154 */
} MapW46ACtrl;

f32 map_w46_a_strafe_orbit_step(MapW46ACtrl *ctrl, f32 max_dist);
void map_w46_a_flyer_init(MapW46ACtrl *ctrl);
void map_w46_a_stalker_die_step(MapW46ACtrl *ctrl, MapW46AActor *actor);
void map_w46_a_beholder_init(MapW46ACtrl *ctrl);
void map_w46_a_beholder_hover_step(MapW46ACtrl *ctrl, MapW46AActor *actor);
void map_w46_a_beholder_beam_step(MapW46ACtrl *ctrl, MapW46AActor *actor);
void map_w46_a_beholder_die_step(MapW46ACtrl *ctrl, MapW46AActor *actor);
void map_w46_a_sentry_init(MapW46ACtrl *ctrl);

extern sceVu0FMATRIX identity_matrix;
extern f32 map_strafe_orbit_thrust;
extern f32 map_enemy_strafe_max_speed;
extern f32 map_enemy_xz_vel_decay;
extern f32 enemy_action_vel_decay;
extern f32 map_beholder_hover_accel_x_2;
extern f32 map_beholder_hover_lift;
extern f32 map_beholder_hover_accel_y;
extern f32 map_beholder_hover_turn_limit;
extern f32 map_beholder_eye_aim_rates[];
extern f32 map_beholder_hover_accel_x;
extern f32 map_beholder_die_hover_lift;
extern f32 map_beholder_die_accel_y;
extern f32 map_beholder_die_turn_limit;

#endif

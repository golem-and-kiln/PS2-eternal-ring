/* Aerial flyer and drake map object AI behaviors, aiming, and movement helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_BEHAV_H
#define ER_MAP_OBJECT_MAPOBJ_BEHAV_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    f32 local_pos[4]; /* 0x40 */
    f32 rot[4];      /* 0x50 */
    u8 pad_60[0x28]; /* 0x60 */
    u8 visible;      /* 0x88 */
    u8 pad_89[3];    /* 0x89 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapObjBehavBone;

typedef struct {
    MapObjBehavBone bones[32]; /* 0x0000 */
} MapObjBehavModel;

typedef struct {
    u8 pad_00[0x70];         /* 0x000 */
    f32 forward[4];          /* 0x070 */
    u8 pad_80[0x10];         /* 0x080 */
    f32 pos[4];              /* 0x090 */
    u8 pad_A0[0x40];         /* 0x0A0 */
    MapObjBehavModel *model; /* 0x0E0 */
    u8 pad_E4[0x65];         /* 0x0E4 */
    u8 anim_channel;         /* 0x149 */
} MapObjBehavActor;

typedef struct MapObjBehavCtrl MapObjBehavCtrl;
typedef void (*MapObjBehavUpdateFn)(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);

struct MapObjBehavCtrl {
    MapObjBehavActor *actor;        /* 0x000 */
    u16 entity_id;                  /* 0x004 */
    u8 pad_06[2];                   /* 0x006 */
    s8 anim_flag_a;                 /* 0x008 */
    s8 anim_flag_b;                 /* 0x009 */
    u8 pad_0A[2];                   /* 0x00A */
    s8 descend_flag;                /* 0x00C */
    s8 move_active;                 /* 0x00D */
    s8 aim_active;                  /* 0x00E */
    s8 track_active;                /* 0x00F */
    u8 pad_10[0x14];                /* 0x010 */
    s32 action_timer;               /* 0x024 */
    s32 motion_timer_a;             /* 0x028 */
    s32 motion_timer_b;             /* 0x02C */
    f32 start_pos[3];               /* 0x030 */
    f32 roll_or_aim_x;              /* 0x03C */
    f32 goal_pos[3];                /* 0x040 */
    f32 breath_scale;               /* 0x04C */
    f32 height_offset;              /* 0x050 */
    f32 max_height;                 /* 0x054 */
    u16 pad_58;                     /* 0x058 */
    u8 flags;                       /* 0x05A */
    u8 pad_5B;                      /* 0x05B */
    s16 reset_flag;                 /* 0x05C */
    u8 pad_5E[0x0E];                /* 0x05E */
    s16 step_timer;                 /* 0x06C */
    s16 step_state;                 /* 0x06E */
    union {
        u64 status_bits;
        struct {
            u8 pad_70[4];
            s16 wait_limit;
        } wait;
    } status;                       /* 0x070 */
    u8 pad_78[0x18];                /* 0x078 */
    f32 velocity[4];                /* 0x090 */
    u8 pad_A0[0x10];                /* 0x0A0 */
    f32 rise_accel;                 /* 0x0B0 */
    u8 pad_B4[0x0C];                /* 0x0B4 */
    MapObjBehavUpdateFn on_update;  /* 0x0C0 */
    u8 pad_C4[8];                   /* 0x0C4 */
    void *on_damage;                /* 0x0CC */
    u8 pad_D0[0x10];                /* 0x0D0 */
    void *on_free_voice;            /* 0x0E0 */
    u8 pad_E4[0x4C];                /* 0x0E4 */
    f32 *target_pos;                /* 0x130 */
};

typedef struct {
    f32 vel[4];      /* 0x00 */
    f32 rise_accel;  /* 0x10 */
    u8 rise_anim;    /* 0x14 */
    u8 fall_anim;    /* 0x15 */
    u8 pad_16[2];    /* 0x16 */
    f32 dist_xz;     /* 0x18 */
} MapObjBehavMoveCfg;

void mapobj_flyer_land_or_recover(MapObjBehavCtrl *ctrl);
void mapobj_flyer_swoop_attack(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
void mapobj_flyer_roost_attack(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
void mapobj_flyer_spawn_proj(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_steer_to_goal(MapObjBehavCtrl *ctrl, s32 check_anim);
s32 mapobj_flyer_check_aggro(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_check_slot_aggro(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
void mapobj_flyer_on_hit(MapObjBehavCtrl *ctrl);
void mapobj_flyer_on_die(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_is_idle_state(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_get_alert_level(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_play_anim_a(MapObjBehavCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
s32 mapobj_flyer_play_anim_b(MapObjBehavCtrl *ctrl, s8 anim_id, s32 blend, s32 flags, f32 speed);
void mapobj_flyer_tilt_wings(MapObjBehavActor *actor, f32 pitch_angle);
void mapobj_flyer_set_goal_pos(MapObjBehavCtrl *ctrl, f32 pos_x, f32 pos_y, f32 pos_z);
void mapobj_flyer_set_orbit_goal(MapObjBehavCtrl *ctrl, f32 angle, f32 height, f32 radius);
void mapobj_flyer_start_death(MapObjBehavCtrl *ctrl);
s32 mapobj_flyer_get_variant_idx(MapObjBehavCtrl *ctrl);
void mapobj_drake_enter_init(MapObjBehavCtrl *ctrl);
void mapobj_drake_init(MapObjBehavCtrl *ctrl, void *init_arg);
void mapobj_drake_idle(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
void mapobj_drake_set_aim_target(MapObjBehavCtrl *ctrl, f32 y_offset);
void mapobj_drake_emit_breath(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor);
s32 mapobj_leap_move_step(MapObjBehavCtrl *ctrl, MapObjBehavActor *actor, MapObjBehavMoveCfg *move_cfg);
s32 mapobj_behav_get_default_mode(void);

extern u8 mapobj_flyer_proj_spawn_offset[];
extern f32 mapobj_flyer_descend_vel_y;
extern f32 mapobj_flyer_max_fall_vel;
extern f32 mapobj_flyer_approach_scale;
extern f32 mapobj_flyer_coast_decay;
extern f32 mapobj_flyer_strafe_speed;
extern sceVu0FMATRIX identity_matrix;
extern f32 mapobj_flyer_vel_y_step;
extern f32 mapobj_drake_breath_pitch_deg;
extern f32 mapobj_drake_breath_offset_y;
extern f32 mapobj_drake_breath_offset_dist;

#endif

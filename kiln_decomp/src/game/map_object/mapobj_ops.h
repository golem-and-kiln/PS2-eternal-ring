/* Map object / winged creature AI, wing kinematics, and animation state helpers. */
#ifndef ER_MAP_OBJECT_MAPOBJ_OPS_H
#define ER_MAP_OBJECT_MAPOBJ_OPS_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    f32 mat[4][4];   /* 0x00 (row 3 at 0x30 is world pos) */
    u8 pad40[0x10];  /* 0x40 */
    f32 wing_rot[4]; /* 0x50 */
    u8 pad60[0x28];  /* 0x60 */
    u8 visible;      /* 0x88 */
    u8 pad89[3];     /* 0x89 */
    u16 state_id;    /* 0x8C */
    u8 pad8E[0x12];  /* 0x8E */
} MapObjBone;

typedef struct {
    MapObjBone bones[41];
} MapObjModel;

typedef struct {
    u8 pad00[0x70];     /* 0x000 */
    f32 forward[4];     /* 0x070 */
    u8 pad80[0x60];     /* 0x080 */
    MapObjModel *model; /* 0x0E0 */
    u8 padE4[0x48];     /* 0x0E4 */
    f32 clip_dist;      /* 0x12C */
} MapObjActor;

typedef struct MapObjCtrl MapObjCtrl;
typedef void (*MapObjActionFn)(MapObjCtrl *ctrl, MapObjActor *actor);
typedef void (*MapObjUpdateFn)(MapObjCtrl *ctrl, MapObjActor *actor);
typedef void (*MapObjHitFn)(MapObjCtrl *ctrl);
typedef void (*MapObjDamageFn)(MapObjCtrl *ctrl, s32 hit_info);

struct MapObjCtrl {
    MapObjActor *actor;            /* 0x000 */
    u8 pad04[9];                   /* 0x004 */
    s8 move_step;                  /* 0x00D */
    s8 aim_enabled;                /* 0x00E */
    s8 track_target;               /* 0x00F */
    s32 action_param;              /* 0x010 */
    u8 pad14[0x10];                /* 0x014 */
    s32 action_timer;              /* 0x024 */
    s32 phase_timer;               /* 0x028 */
    MapObjActionFn action_fn;      /* 0x02C */
    u8 pad30[0x10];                /* 0x030 */
    s32 sub_mode;                  /* 0x040 */
    MapObjActionFn wing_action_fn; /* 0x044 */
    f32 aim_yaw;                   /* 0x048 */
    f32 wing_tilt;                 /* 0x04C */
    u8 pad50[0x0A];                /* 0x050 */
    u8 flags;                      /* 0x05A */
    u8 pad5B[0x11];                /* 0x05B */
    s16 step_timer;                /* 0x06C */
    s16 step_state;                /* 0x06E */
    u8 pad70[4];                   /* 0x070 */
    s16 wait_limit;                /* 0x074 */
    u8 pad76[0x0A];                /* 0x076 */
    f32 hover_speed;               /* 0x080 */
    f32 move_speed;                /* 0x084 */
    f32 turn_speed;                /* 0x088 */
    u8 pad8C[4];                   /* 0x08C */
    f32 velocity[4];               /* 0x090 */
    u8 padA0[0x20];                /* 0x0A0 */
    MapObjUpdateFn on_update;      /* 0x0C0 */
    MapObjHitFn on_hit_a;          /* 0x0C4 */
    MapObjHitFn on_hit_b;          /* 0x0C8 */
    MapObjDamageFn on_damage;      /* 0x0CC */
    u8 padD0[0x60];                /* 0x0D0 */
    f32 *target_pos;               /* 0x130 */
};

void mapobj_step_idle_motion(MapObjCtrl *ctrl);
void mapobj_nop_action(void);
void mapobj_step_chase_motion(MapObjCtrl *ctrl, MapObjActor *actor);
void mapobj_update_primary(MapObjCtrl *ctrl, MapObjActor *actor);
s32 mapobj_register_callbacks(MapObjCtrl *ctrl);
void mapobj_trigger_death_fx(MapObjCtrl *ctrl);
void mapobj_spawn_bone17_fx(MapObjCtrl *ctrl);
s32 mapobj_toggle_attack_anim(s32 anim_id);
s32 mapobj_blend_idle_anim(MapObjCtrl *ctrl, s32 timer);
void mapobj_aim_upper_bones(MapObjCtrl *ctrl, MapObjActor *actor);
void mapobj_set_action(MapObjCtrl *ctrl, MapObjActionFn action_fn);
void mapobj_set_action_if_changed(MapObjCtrl *ctrl, MapObjActionFn action_fn);
void mapobj_winged_hover_rise(MapObjCtrl *ctrl);
void mapobj_winged_retreat(MapObjCtrl *ctrl);
void mapobj_winged_finish_step(MapObjCtrl *ctrl);
void mapobj_winged_turn_and_fly(MapObjCtrl *ctrl);
void mapobj_winged_spawn_bone14_fx(MapObjCtrl *ctrl);
s32 mapobj_winged_toggle_shot_anim(s32 anim_id);
s32 mapobj_winged_blend_idle(MapObjCtrl *ctrl, s32 timer);
void mapobj_winged_update(MapObjCtrl *ctrl, MapObjActor *actor);
void mapobj_winged_aim_bones(MapObjCtrl *ctrl, MapObjActor *actor);
void mapobj_winged_update_wings(MapObjActor *actor, f32 tilt);
void mapobj_winged_on_hit(MapObjCtrl *ctrl);
void mapobj_winged_nop(void);
void mapobj_winged_on_damage(MapObjCtrl *ctrl, s32 hit_info);

extern f32 mapobj_chase_move_speed;
extern f32 mapobj_chase_turn_rate;
extern u8 mapobj_upper_bone_a_aim_limits_rad[];
extern u8 mapobj_upper_bone_aim_limits[];
extern f32 mapobj_upper_bone_a_aim_rate;
extern f32 mapobj_upper_bone_aim_rate;
extern f32 mapobj_winged_fly_tilt_deg;
extern sceVu0FMATRIX identity_matrix;
extern u8 mapobj_winged_head_aim_limits_c[];
extern u8 mapobj_winged_mid_neck_aim_limits[];
extern u8 mapobj_winged_bone4_aim_limits[];
extern f32 mapobj_winged_head_aim_rate_2;
extern f32 mapobj_winged_bone6_aim_rate;
extern f32 mapobj_winged_head_aim_rate;

#endif

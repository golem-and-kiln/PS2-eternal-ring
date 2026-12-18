/* Wyvern boss AI/kinematics, wind zone controller, and enemy debug menu helpers. */
#ifndef ER_ENEMY_ENEMY_OPS_H
#define ER_ENEMY_ENEMY_OPS_H

#include "common.h"

typedef struct {
    f32 mat[4][4];    /* 0x00 (row 3 at 0x30 is world pos) */
    f32 local_pos[4]; /* 0x40 */
    u8 pad50[0x38];   /* 0x50 */
    u8 visible;       /* 0x88 */
    u8 pad89[3];      /* 0x89 */
    u16 state_id;     /* 0x8C */
    u8 pad8E[0x12];   /* 0x8E */
} EnemyBone;

typedef struct {
    EnemyBone bones[41];
} EnemyModel;

typedef struct {
    u8 pad00[0x70];    /* 0x00 */
    f32 forward[4];    /* 0x70 */
    u8 pad80[0x10];    /* 0x80 */
    f32 pos[4];        /* 0x90 */
    f32 rot[4];        /* 0xA0 */
    f32 scale[4];      /* 0xB0 */
    u8 padC0[0x20];    /* 0xC0 */
    EnemyModel *model; /* 0xE0 */
    u8 padE4[0x38];    /* 0xE4 */
    s32 user_data;     /* 0x11C */
} EnemyActor;

typedef struct EnemyCtrl EnemyCtrl;
typedef void (*EnemyActionFn)(EnemyCtrl *ctrl);

struct EnemyCtrl {
    EnemyActor *actor;       /* 0x000 */
    u8 pad04[7];             /* 0x004 */
    s8 anim_id;              /* 0x00B */
    s8 hit_flag;             /* 0x00C */
    s8 move_step;            /* 0x00D */
    s8 phase;                /* 0x00E */
    s8 track_target;         /* 0x00F */
    u8 pad10[0x10];          /* 0x010 */
    s32 life_timer;          /* 0x020 */
    s32 move_timer;          /* 0x024 */
    s32 phase_timer;         /* 0x028 */
    s32 wait_limit;          /* 0x02C */
    u8 pad30[0x14];          /* 0x030 */
    f32 speed_scale;         /* 0x044 */
    f32 aim_yaw_rate;        /* 0x048 */
    EnemyActionFn action_fn; /* 0x04C */
    u8 pad50[0x1C];          /* 0x050 */
    s16 step_timer;          /* 0x06C */
    s16 step_state;          /* 0x06E */
    u8 pad70[0xC0];          /* 0x070 */
    f32 *target_pos;         /* 0x130 */
};

typedef struct {
    u8 pad00[8];     /* 0x00 */
    EnemyCtrl *owner; /* 0x08 */
} EnemyHitInfo;

typedef struct {
    EnemyActor *actor; /* 0x00 */
    u8 pad04[0x60];    /* 0x04 */
    s16 health;        /* 0x64 */
    u8 pad66[0x1A];    /* 0x66 */
    f32 spawn_pos[4];  /* 0x80 */
} WindZoneCtrl;

typedef struct EnemyDebugMenu EnemyDebugMenu;
typedef void (*EnemyDebugMenuFn)(EnemyDebugMenu *menu);
typedef void (*EnemyDebugRunFn)(EnemyDebugMenu *menu, EnemyCtrl *ctrl, s32 user_data, EnemyActor *actor);

struct EnemyDebugMenu {
    EnemyDebugRunFn handler; /* 0x00 */
    s32 initialized;         /* 0x04 */
    s32 counter;             /* 0x08 */
    s32 selected;            /* 0x0C */
};

s32 enemy_wyvern_check_hit_range(EnemyCtrl *ctrl, f32 *target_pos);
s32 enemy_wyvern_on_hit(EnemyCtrl *ctrl);
void enemy_wyvern_update_death(EnemyCtrl *ctrl);
void enemy_wyvern_on_collide(EnemyCtrl *ctrl, EnemyHitInfo *hit);
void enemy_wyvern_action_idle(EnemyCtrl *ctrl);
void enemy_wyvern_action_hover(EnemyCtrl *ctrl);
void enemy_wyvern_action_descend(EnemyCtrl *ctrl);
void enemy_wyvern_action_recoil(EnemyCtrl *ctrl);
void enemy_wyvern_aim_wing(EnemyCtrl *ctrl, s32 bone_idx, f32 offset_y, f32 scale);
void enemy_wyvern_reset_swim(EnemyCtrl *ctrl);
s32 enemy_wyvern_step_swim(EnemyCtrl *ctrl, s32 unused, s32 sync_sub);
void enemy_wyvern_nop(void);
s32 enemy_wyvern_check_dead(EnemyCtrl *ctrl);
void enemy_wyvern_set_action(EnemyCtrl *ctrl, EnemyActionFn action_fn);
void wind_zone_setup(WindZoneCtrl *wind, EnemyActor *actor);
void wind_zone_think(WindZoneCtrl *wind, EnemyActor *actor);
void enemy_debug_menu_init(void);
void enemy_debug_menu_set_state(EnemyDebugMenu *menu, EnemyDebugMenuFn handler);

extern f32 enemy_wyvern_hit_range;
extern u8 enemy_wyvern_wing_aim_limits_a[];
extern u8 enemy_wyvern_wing_alt_aim_limits_deg[];
extern f32 enemy_wyvern_swim_turn_rate;
extern f32 game_camera[];
extern s32 pad_debug_buttons_held;
extern s32 pad_debug_buttons_pressed;
extern f32 wind_zone_default_yaw_deg;
extern EnemyDebugMenu enemy_debug_menu;

#endif

/* Boss part initialization and flyer AI state helpers (0x00140868 - 0x00140F0F). */
#ifndef ER_COLLISION_COLLISION_W46_C_H
#define ER_COLLISION_COLLISION_W46_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90];           /* 0x000 */
    f32 pos[4];                /* 0x090 */
    f32 rot[4];                /* 0x0A0 */
    u8 pad_B0[0x7C];           /* 0x0B0 */
    f32 range_limit;           /* 0x12C */
} CollisionW46CActor;

typedef struct CollisionW46CCtrl CollisionW46CCtrl;

struct CollisionW46CCtrl {
    CollisionW46CActor *actor; /* 0x000 */
    u8 pad_04[0x0A];           /* 0x004 */
    s8 phase;                  /* 0x00E */
    s8 sub_phase;              /* 0x00F */
    u8 pad_10[0x1C];           /* 0x010 */
    s32 mode_id;               /* 0x02C */
    f32 start_yaw;             /* 0x030 */
    f32 target_yaw;            /* 0x034 */
    u8 pad_38[0x08];           /* 0x038 */
    f32 forward_speed;         /* 0x040 */
    f32 strafe_speed;          /* 0x044 */
    f32 hover_height;          /* 0x048 */
    u8 pad_4C[0x0C];           /* 0x04C */
    u8 pad_58[0x02];           /* 0x058 */
    u8 state_flags;            /* 0x05A */
    u8 pad_5B[0x09];           /* 0x05B */
    s16 life_timer;            /* 0x064 */
    u8 pad_66[0x06];           /* 0x066 */
    s16 step_timer;            /* 0x06C */
    s16 step_state;            /* 0x06E */
    u8 pad_70[0x14];           /* 0x070 */
    f32 init_hover_height;     /* 0x084 */
    u8 pad_88[0x18];           /* 0x088 */
    f32 fly_dir[4];            /* 0x0A0 */
    u8 pad_B0[0x10];           /* 0x0B0 */
    void *on_spawn;            /* 0x0C0 */
    void *on_damage;           /* 0x0C4 */
    void *on_die;              /* 0x0C8 */
    void *on_step;             /* 0x0CC */
    u8 pad_D0[0x04];           /* 0x0D0 */
    void *on_hit_check;        /* 0x0D4 */
    void *on_event;            /* 0x0D8 */
    u8 pad_DC[0x08];           /* 0x0DC */
    f32 sight_range;           /* 0x0E4 */
    u8 pad_E8[0x48];           /* 0x0E8 */
    f32 *target_pos;           /* 0x130 */
    u8 pad_134[0x20];          /* 0x134 */
    u8 flyer_timer;            /* 0x154 */
    u8 pad_155[0x0F];          /* 0x155 */
    void *on_sync;             /* 0x164 */
};

void collision_w46_c_init_boss_part(CollisionW46CCtrl *ctrl);
void collision_w46_c_flyer_init(CollisionW46CCtrl *ctrl);
void collision_w46_c_flyer_turn_back(CollisionW46CCtrl *ctrl, CollisionW46CActor *actor);
void collision_w46_c_flyer_chase(CollisionW46CCtrl *ctrl, CollisionW46CActor *actor);

extern f32 player_flyer_chase_accel;
extern f32 player_flyer_takeoff_speed;
extern f32 flyer_chase_strafe_decay;

#endif

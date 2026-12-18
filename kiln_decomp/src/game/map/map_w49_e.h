/* Map guardian, map object, and winged creature AI step handlers. */
#ifndef ER_MAP_MAP_W49_E_H
#define ER_MAP_MAP_W49_E_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x48]; /* 0x40 */
    u8 visible;      /* 0x88 */
    u8 pad_89[0x03]; /* 0x89 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW49EBone;       /* 0xA0 */

typedef struct {
    MapW49EBone bones[32];
} MapW49EModel;

typedef struct {
    u8 pad_00[0x90];     /* 0x000 */
    f32 pos[4];          /* 0x090 */
    f32 rot[4];          /* 0x0A0 */
    u8 pad_B0[0x30];     /* 0x0B0 */
    MapW49EModel *model; /* 0x0E0 */
    u8 pad_E4[0x48];     /* 0x0E4 */
    f32 turn_speed;      /* 0x12C */
} MapW49EActor;

typedef struct {
    MapW49EActor *actor; /* 0x000 */
    u8 pad_04[0x04];     /* 0x004 */
    s8 hit_flag_a;       /* 0x008 */
    s8 hit_flag_b;       /* 0x009 */
    u8 pad_0A[0x03];     /* 0x00A */
    s8 wing_mode;        /* 0x00D */
    u8 pad_0E;           /* 0x00E */
    u8 track_target;     /* 0x00F */
    s32 action_param;    /* 0x010 */
    u8 pad_14[0x18];     /* 0x014 */
    s32 cast_cooldown;   /* 0x02C */
    f32 start_yaw;       /* 0x030 */
    u8 pad_34[0x0C];     /* 0x034 */
    s32 sub_mode;        /* 0x040 */
    u8 pad_44[0x04];     /* 0x044 */
    s32 aim_yaw;         /* 0x048 */
    s32 aim_pitch;       /* 0x04C */
    u8 pad_50[0x0A];     /* 0x050 */
    u8 status_flags;     /* 0x05A */
    u8 pad_5B[0x11];     /* 0x05B */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x04];     /* 0x070 */
    s16 wait_limit;      /* 0x074 */
    u8 pad_76[0x0A];     /* 0x076 */
    f32 hover_height;    /* 0x080 */
    s32 wing_phase;      /* 0x084 */
    f32 hover_speed;     /* 0x088 */
    u8 pad_8C[0x34];     /* 0x08C */
    void *on_update;     /* 0x0C0 */
    void *on_hit_a;      /* 0x0C4 */
    void *on_hit_b;      /* 0x0C8 */
    void *on_damage;     /* 0x0CC */
} MapW49ECtrl;

void map_w49_e_guardian_cast(MapW49ECtrl *ctrl, MapW49EActor *actor);
void map_w49_e_guardian_combo(MapW49ECtrl *ctrl, MapW49EActor *actor);
s32 map_w49_e_mapobj_attack_step(MapW49ECtrl *ctrl, s32 anim_id, s32 timer);
void map_w49_e_winged_init(MapW49ECtrl *ctrl);
void map_w49_e_winged_hover(MapW49ECtrl *ctrl, MapW49EActor *actor);

extern f32 map_w49_e_guardian_combo_vel_decay;
extern f32 map_w49_e_spell_offset_max;
#endif

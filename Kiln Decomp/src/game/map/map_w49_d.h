/* Map lurker spit, stalker init/swim, and guardian init helpers. */
#ifndef ER_MAP_MAP_W49_D_H
#define ER_MAP_MAP_W49_D_H

#include "common.h"

typedef struct {
    f32 mat[4][4];   /* 0x00 */
    u8 pad_40[0x4C]; /* 0x40 */
    u16 state_id;    /* 0x8C */
    u8 pad_8E[0x12]; /* 0x8E */
} MapW49DBone;       /* 0xA0 */

typedef struct {
    MapW49DBone bones[41];
} MapW49DModel;

typedef struct {
    u8 pad_00[0xA0];     /* 0x000 */
    f32 rot[4];          /* 0x0A0 */
    u8 pad_B0[0x30];     /* 0x0B0 */
    MapW49DModel *model; /* 0x0E0 */
    u8 pad_E4[0x48];     /* 0x0E4 */
    f32 voice_range;     /* 0x12C */
} MapW49DActor;

typedef struct {
    MapW49DActor *actor; /* 0x000 */
    u8 pad_04[0x0B];     /* 0x004 */
    s8 alt_flag;         /* 0x00F */
    u8 pad_10[0x18];     /* 0x010 */
    s32 swim_step;       /* 0x028 */
    s32 swim_timer;      /* 0x02C */
    u8 pad_30[0x3C];     /* 0x030 */
    s16 step_timer;      /* 0x06C */
    s16 step_state;      /* 0x06E */
    u8 pad_70[0x50];     /* 0x070 */
    void *on_cleanup;    /* 0x0C0 */
    void *on_hit_a;      /* 0x0C4 */
    void *on_hit_b;      /* 0x0C8 */
    void *on_die;        /* 0x0CC */
    u8 pad_D0[0x86];     /* 0x0D0 */
    s8 move_slot;        /* 0x156 */
} MapW49DCtrl;

void map_w49_d_lurker_spit(MapW49DCtrl *ctrl, MapW49DActor *actor);
void map_w49_d_stalker_init(MapW49DCtrl *ctrl);
s32 map_w49_d_stalker_swim_step(MapW49DCtrl *ctrl, MapW49DActor *actor, s32 sync_sub);
void map_w49_d_guardian_init(MapW49DCtrl *ctrl);

extern f32 map_stalker_swim_forward_speed;
extern f32 map_stalker_swim_accel;
extern f32 map_stalker_swim_max_speed;

#endif

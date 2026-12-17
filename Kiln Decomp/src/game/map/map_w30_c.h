/* Map object and flyer entity lifecycle and effect cleanup helpers. */
#ifndef ER_MAP_MAP_W30_C_H
#define ER_MAP_MAP_W30_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    s32 stop_flag;   /* 0x10 */
} MapW30CEffect;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
    f32 rot[4];      /* 0xA0 */
} MapW30CActor;

typedef struct {
    MapW30CActor *actor;   /* 0x000 */
    u8 pad_04[0x10];       /* 0x004 */
    MapW30CEffect *effect; /* 0x014 */
    u8 pad_18[0x28];       /* 0x018 */
    f32 goal_pos[3];       /* 0x040 */
    f32 breath_scale;      /* 0x04C */
    u8 pad_50[0x0A];       /* 0x050 */
    u8 flags;              /* 0x05A */
    u8 pad_5B[0x13];       /* 0x05B */
    s16 step_state;        /* 0x06E */
    u8 pad_70[0x20];       /* 0x070 */
    f32 velocity[4];       /* 0x090 */
    u8 pad_A0[0x10];       /* 0x0A0 */
    f32 rise_accel;        /* 0x0B0 */
} MapW30CCtrl;

void map_w30_c_nop_init(void);
void map_w30_c_cleanup_voice(MapW30CCtrl *ctrl);
void map_w30_c_enter_state_a(MapW30CCtrl *ctrl);
void map_w30_c_fall_and_deactivate(MapW30CCtrl *ctrl);
void map_w30_c_nop_hit(void);
void map_w30_c_nop_die(void);
void map_w30_c_clear_effect(MapW30CCtrl *ctrl);
void map_w30_c_flyer_idle_setup(MapW30CCtrl *ctrl, MapW30CActor *actor);

#endif

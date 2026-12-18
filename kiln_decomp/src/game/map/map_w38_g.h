/* Hover guardian alert drop and idle step handlers. */
#ifndef ER_MAP_MAP_W38_G_H
#define ER_MAP_MAP_W38_G_H

#include "common.h"

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} MapW38GActor;

typedef struct {
    u8 pad_00[0x5A];  /* 0x00 */
    u8 motion_flags;  /* 0x5A */
    u8 pad_5B[0x11];  /* 0x5B */
    s16 step_timer;   /* 0x6C */
    s16 step_state;   /* 0x6E */
    u64 state_flags;  /* 0x70 */
    u8 pad_78[0x08];  /* 0x78 */
    f32 spawn_pos[4]; /* 0x80 */
    f32 push_vel[4];  /* 0x90 */
} MapW38GCtrl;

void map_w38_g_hover_guard_drop_step(MapW38GCtrl *ctrl, MapW38GActor *actor);
void map_w38_g_hover_guard_idle_step(MapW38GCtrl *ctrl);

extern s32 pad_buttons_pressed;
extern f32 hover_guard_drop_init_vel_y;
extern f32 hover_guard_drop_gravity;

#endif

/* Actor camera vector synchronization helpers. */
#ifndef ER_CORE_GAME_LOOP_D_H
#define ER_CORE_GAME_LOOP_D_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR pos; /* 0x00 */
    sceVu0FVECTOR rot; /* 0x10 */
} GameLoopDCamera;     /* 0x20 */

typedef struct {
    u8 pad_00[0x1E4]; /* 0x000 */
    u16 flags;        /* 0x1E4 */
} GameLoopDActorModel;

typedef struct {
    u8 pad_00[0x11C];           /* 0x000 */
    GameLoopDActorModel *model; /* 0x11C */
} GameLoopDActor;

typedef struct {
    GameLoopDActor *actor; /* 0x000 */
    u8 pad_04[0x10C];      /* 0x004 */
    sceVu0FVECTOR cam_pos; /* 0x110 */
    sceVu0FVECTOR cam_rot; /* 0x120 */
    f32 *cam_pos_ptr;      /* 0x130 */
    f32 *cam_rot_ptr;      /* 0x134 */
    u8 pad_138[0x48];      /* 0x138 */
} GameLoopDActorSlot;      /* 0x180 */

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    u16 active_slots; /* 0x04 */
} GameLoopDStageControl;

extern f32 ui_actor_cam_fallback_pos[];
extern GameLoopDCamera game_camera;
extern f32 game_camera_rot[];
extern GameLoopDActorSlot active_actor_slots[0x40];
extern GameLoopDStageControl *stage_control;

extern void Vector_Copy(void *dst, void *src);

void game_loop_d_sync_actor_saved_camera(void);
void game_loop_d_sync_actor_camera(void);

#endif

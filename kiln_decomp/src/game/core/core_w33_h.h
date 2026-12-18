/* Player platform delta application and camera recoil decay helpers. */
#ifndef ER_CORE_CORE_W33_H_H
#define ER_CORE_CORE_W33_H_H

#include "common.h"

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} CoreW33HCamera;

typedef struct {
    u8 pad_00[0x90]; /* 0x00 */
    f32 pos[4];      /* 0x90 */
} CoreW33HPlatformActor;

typedef struct {
    u8 pad_00[0x40];                       /* 0x000 */
    f32 anchor_pos[4];                     /* 0x040 */
    u8 pad_50[0x20];                       /* 0x050 */
    f32 fog_scroll_delta[3];               /* 0x070 */
    u8 pad_7C[0x5C];                       /* 0x07C */
    CoreW33HPlatformActor *platform_actor; /* 0x0D8 */
    u8 pad_DC[0x08];                       /* 0x0DC */
    f32 eye_height_offset;                 /* 0x0E4 */
    u8 pad_E8[0xC8];                       /* 0x0E8 */
    u8 recoil_flag_a;                      /* 0x1B0 */
    u8 recoil_flag_b;                      /* 0x1B1 */
    s16 recoil_timer;                      /* 0x1B2 */
} CoreW33HRenderWork;

extern CoreW33HCamera game_camera;
extern CoreW33HRenderWork player_render_work;
extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Subtract(f32 *dst, f32 *lhs, f32 *rhs);

void core_w33_h_apply_platform_delta(void);
void core_w33_h_decay_camera_recoil(void);

#endif

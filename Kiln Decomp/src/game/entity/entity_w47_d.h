/* Entity radial clamping and screen-space bounds helpers. */
#ifndef ER_ENTITY_ENTITY_W47_D_H
#define ER_ENTITY_ENTITY_W47_D_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    u8 pad_00[0x120];   /* 0x000 */
    f32 roam_bounds[4]; /* 0x120 */
} EntityW47DActor;

typedef struct {
    EntityW47DActor *actor;   /* 0x000 */
    u8 pad_04[0x7C];          /* 0x004 */
    sceVu0FVECTOR anchor_pos; /* 0x080 */
} EntityW47DCtrl;

extern void Vector_Copy(void *dst, void *src);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vu0_SetModelMatrix(void *matrix, void *vec);

s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, EntityW47DCtrl *ctrl, f32 *target_pos);
s32 entity_w47_d_project_check_bounds(f32 *world_pos, s32 half_w, s32 half_h);

#endif

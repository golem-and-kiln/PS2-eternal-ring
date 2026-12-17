/* Point-capsule collision test against scratchpad collision result. */
#ifndef ER_CORE_CORE_W45_H_H
#define ER_CORE_CORE_W45_H_H

#include "common.h"

#define CORE_W45_H_SPR_BASE 0x70000000
#define CORE_W45_H_COLLISION ((CoreW45HCollisionResult *)CORE_W45_H_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit;      /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW45HCollisionResult;

extern void Vector_Copy(void *dst, void *src);
extern void Vector_Add(void *dst, void *lhs, void *rhs);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void Vector_Scale(void *dst, void *src, f32 scale);

void core_w45_h_test_point_capsule(f32 *point, f32 *base, f32 *axis, f32 reach_squared, f32 length);

#endif

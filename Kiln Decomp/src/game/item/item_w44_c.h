/* Block copy, model part lookup, and XZ aiming helpers. */
#ifndef ER_ITEM_ITEM_W44_C_H
#define ER_ITEM_ITEM_W44_C_H

#include "common.h"

typedef struct {
    u8 raw[0x40]; /* 0x00 */
} ItemW44CBlock64;

typedef struct {
    u8 pad_00[0x78]; /* 0x00 */
    u8 part_state;   /* 0x78 */
    u8 pad_79[0x27]; /* 0x79 */
} ItemW44CModelPart; /* 0xA0 */

typedef struct {
    u8 pad_00[0x04];          /* 0x00 */
    u16 part_count;           /* 0x04 */
    u8 pad_06[0xDA];          /* 0x06 */
    ItemW44CModelPart *parts; /* 0xE0 */
} ItemW44CPartModel;

typedef struct {
    u8 pad_00[0x10]; /* 0x00 */
    f32 pos[4];      /* 0x10 */
    f32 rot[4];      /* 0x20 */
    u8 pad_30[0x50]; /* 0x30 */
    f32 drag;        /* 0x80 */
    u8 pad_84[0x0C]; /* 0x84 */
} ItemW44CEffect;

extern f32 atan2f(f32 y, f32 x);
extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);

void item_w44_c_copy_block64(ItemW44CBlock64 *src, ItemW44CBlock64 *dst);
s32 item_w44_c_find_active_part(ItemW44CPartModel *model);
void item_w44_c_aim_effect_xz(ItemW44CEffect *effect, f32 *target_pos);

#endif

/* Player spell target hit-check helper (0x001A0148 - 0x001A0203). */
#ifndef ER_PLAYER_PLAYER_W40_C_H
#define ER_PLAYER_PLAYER_W40_C_H

#include "common.h"
#include "math/vec_math.h"

typedef struct {
    u32 pad_00; /* 0x00 */
    f32 radius; /* 0x04 */
} PlayerW40CMeta;

typedef struct {
    u16 active;           /* 0x00 */
    u16 pad_02;           /* 0x02 */
    u8 pad_04[0x4C];      /* 0x04 */
    f32 pos[4];           /* 0x50 */
    u8 pad_60[0x14];      /* 0x60 */
    PlayerW40CMeta *meta; /* 0x74 */
    u8 pad_78[0x28];      /* 0x78 */
} __attribute__((aligned(8))) PlayerW40CTarget;

typedef struct {
    u16 active;               /* 0x00 */
    u16 pad_02;               /* 0x02 */
    u32 timer;                /* 0x04 */
    u8 pad_08[0x18];          /* 0x08 */
    PlayerW40CTarget *target; /* 0x20 */
    u8 pad_24[0x2C];          /* 0x24 */
    f32 pos[4];               /* 0x50 */
    u8 pad_60[0x14];          /* 0x60 */
    PlayerW40CMeta *meta;     /* 0x74 */
    u8 pad_78[0x28];          /* 0x78 */
} __attribute__((aligned(8))) PlayerW40CSpell;

extern s32 effect_check_target_in_view(PlayerW40CTarget *target, f32 *out_dist);

s32 player_w40_c_check_target_hit(PlayerW40CSpell *spell);

#endif

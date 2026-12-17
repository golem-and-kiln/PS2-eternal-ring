/* Player spell reflection helper. */
#ifndef ER_PLAYER_PLAYER_W48_G_H
#define ER_PLAYER_PLAYER_W48_G_H

#include "common.h"

typedef struct PlayerW48GSpell {
    u16 active;                     /* 0x00 */
    u16 pad_02;                     /* 0x02 */
    u32 timer;                      /* 0x04 */
    void *owner;                    /* 0x08 */
    u32 flags;                      /* 0x0C */
    s32 max_timer;                  /* 0x10 */
    s32 sub_timer;                  /* 0x14 */
    s32 state;                      /* 0x18 */
    u8 pad_1C[0x04];                /* 0x1C */
    struct PlayerW48GSpell *target; /* 0x20 */
    u8 pad_24[0x2C];                /* 0x24 */
    f32 pos[4];                     /* 0x50 */
    f32 rot[4];                     /* 0x60 */
    u8 pad_70[0x30];                /* 0x70 */
} __attribute__((aligned(8))) PlayerW48GSpell;

extern s32 sound_ops_a_play_se_3d(s32 sfx_id, s32 packed_param, f32 *pos, f32 volume);

void player_w48_g_reflect_target_spell(PlayerW48GSpell *spell);

#endif

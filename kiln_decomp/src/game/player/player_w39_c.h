/* Player spell initialization helper (0x00199D48 - 0x00199E03). */
#ifndef ER_PLAYER_PLAYER_W39_C_H
#define ER_PLAYER_PLAYER_W39_C_H

#include "common.h"
#include <libvu0.h>

typedef struct {
    sceVu0FVECTOR vec;
} PlayerW39CVec4;

typedef struct {
    u8 pad_00[0x180]; /* 0x000 */
} PlayerW39CActorSlot;

typedef struct {
    u16 active;                  /* 0x00 */
    u16 pad_02;                  /* 0x02 */
    u32 timer;                   /* 0x04 */
    u8 pad_08[0x10];             /* 0x08 */
    s32 state;                   /* 0x18 */
    u32 pad_1C;                  /* 0x1C */
    PlayerW39CActorSlot *target; /* 0x20 */
    u8 pad_24[0x7C];             /* 0x24 */
} __attribute__((aligned(8))) PlayerW39CSpell;

extern const PlayerW39CVec4 effect_color_128_vec4;
extern const PlayerW39CVec4 player_spell_scale_vec4;

extern PlayerW39CActorSlot *effect_find_nearest_target(f32 *out_dist);
extern void effect_w29_b_set_active_actor_marks(s32 value);
extern PlayerW39CSpell *menu_spell_find_matching_slot(PlayerW39CSpell *spell);
extern s32 ring_cast_b_sync_target_pos(PlayerW39CSpell *spell);

void player_w39_c_spell_init(PlayerW39CSpell *spell);

#endif

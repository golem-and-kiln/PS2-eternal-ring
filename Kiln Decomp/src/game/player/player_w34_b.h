/* Player spell state initialization and update dispatcher. */
#ifndef ER_PLAYER_PLAYER_W34_B_H
#define ER_PLAYER_PLAYER_W34_B_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 pad_02;      /* 0x02 */
    s32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    void *meta;      /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[2];    /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) PlayerW34BSpell;

typedef void (*PlayerW34BStateFunc)(PlayerW34BSpell *spell);

extern PlayerW34BStateFunc player_ground_stream_state_funcs[];

extern void effect_w33_c_find_spell_target(PlayerW34BSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(PlayerW34BSpell *spell, f32 radius);
extern void effect_w46_e_bind_spell_target(PlayerW34BSpell *spell);

void player_w34_b_spell_init(PlayerW34BSpell *spell);
void player_w34_b_spell_update(PlayerW34BSpell *spell);

#endif

/* Player spell initialization handler. */
#ifndef ER_PLAYER_PLAYER_W35_H_H
#define ER_PLAYER_PLAYER_W35_H_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 timer;       /* 0x04 */
    void *owner;     /* 0x08 */
    u32 flags;       /* 0x0C */
    s32 max_timer;   /* 0x10 */
    s32 sub_timer;   /* 0x14 */
    s32 state;       /* 0x18 */
    u8 pad_1C[0x34]; /* 0x1C */
    f32 pos[4];      /* 0x50 */
    f32 rot[4];      /* 0x60 */
    s32 kind;        /* 0x70 */
    u8 *meta;        /* 0x74 */
    s8 active_flag;  /* 0x78 */
    u8 pad_79[2];    /* 0x79 */
    s8 se_slot;      /* 0x7B */
    u8 pad_7C[0x24]; /* 0x7C */
} __attribute__((aligned(8))) PlayerW35HSpell;

extern PlayerW35HSpell *menu_spell_find_matching_slot(PlayerW35HSpell *spell);
extern void effect_w45_a_offset_pos_by_rot(PlayerW35HSpell *spell, f32 radius);

void player_w35_h_spell_init(PlayerW35HSpell *spell);

#endif

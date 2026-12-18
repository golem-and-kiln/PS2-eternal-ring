/* Nearest active spell slot target search helper. */
#ifndef ER_ITEM_ITEM_SPELL_TARGET_H
#define ER_ITEM_ITEM_SPELL_TARGET_H

#include "common.h"

typedef struct {
    u16 active;      /* 0x00 */
    u16 spell_id;    /* 0x02 */
    u32 pad_04[2];   /* 0x04 */
    u32 flags;       /* 0x0C */
    u8 pad_10[0x40]; /* 0x10 */
    f32 pos[4];      /* 0x50 */
    u8 pad_60[0x40]; /* 0x60 */
} __attribute__((aligned(8))) ItemSpellTargetSlot;

extern ItemSpellTargetSlot menu_spell_slots[0x200];

extern f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
extern s32 effect_w45_a_is_special_spell(s32 spell_id);

ItemSpellTargetSlot *item_spell_find_nearest_target(ItemSpellTargetSlot *self, f32 *pos, s32 team, f32 *out_dist);

#endif

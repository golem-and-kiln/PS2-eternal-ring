/* Nearest active non-special spell slot target search for homing and ring-cast spells. */
#include "common.h"
#include "item/item_spell_target.h"

ItemSpellTargetSlot *item_spell_find_nearest_target(ItemSpellTargetSlot *self, f32 *pos, s32 team, f32 *out_dist) {
    ItemSpellTargetSlot *slot = menu_spell_slots;
    s32 best_index = -1;
    f32 best_dist = 1e+07f;
    s32 slot_index;

    for (slot_index = 0; slot_index < 0x200; slot_index += 1, slot += 1) {
        f32 dist;

        if (slot->active == 0) {
            continue;
        }
        if (self == slot) {
            continue;
        }
        if ((s32)((slot->flags & 0x300U) >> 8) != team) {
            continue;
        }
        if (effect_w45_a_is_special_spell(slot->spell_id) != 0) {
            continue;
        }
        dist = Vec_Distance3D(pos, slot->pos);
        if (dist < best_dist) {
            best_dist = dist;
            best_index = slot_index;
        }
    }

    *out_dist = best_dist;
    if (best_index == -1) {
        return NULL;
    }
    return &menu_spell_slots[best_index];
}

/* Owned ring menu list builder. */
#include "ring/ring_ops.h"

void ring_build_owned_list(void) {
    s32 i;
    s32 entry_count;
    s8 *owned_counts;

    for (i = 0; i < 0x80; i++) {
        RingMenuListEntry *list = ring_menu_list_entries;
        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    entry_count = 0;
    owned_counts = (s8 *)ring_owned_counts;
    for (i = 0; i < 0x80; i++) {
        if (owned_counts[i] != 0) {
            ring_menu_list_entries[entry_count].slot_id = i;
            ring_menu_list_entries[entry_count].quantity = (u8)owned_counts[i];
            ring_menu_list_entries[entry_count].category = item_get_ring_category(i);
            entry_count += 1;
        }
    }
    ring_menu_entry_count = entry_count;
}

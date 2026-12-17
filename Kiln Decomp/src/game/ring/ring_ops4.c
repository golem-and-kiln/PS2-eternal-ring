/* Owned magic menu list builder. */
#include "ring/ring_ops.h"

void ring_build_magic_list(void) {
    s32 i;
    s32 entry_count;
    s8 *magic_levels;

    for (i = 0; i < 0x80; i++) {
        RingMenuListEntry *list = ring_menu_list_entries;
        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    entry_count = 0;
    magic_levels = (s8 *)magic_level_table;
    for (i = 0; i < 0x40; i++) {
        if (magic_levels[i] != 0) {
            ring_menu_list_entries[entry_count].slot_id = i;
            ring_menu_list_entries[entry_count].quantity = (u8)magic_levels[i];
            ring_menu_list_entries[entry_count].category = *(u8 *)(magic_info_table + i * 0x80);
            entry_count += 1;
        }
    }
    ring_menu_entry_count = entry_count;
}

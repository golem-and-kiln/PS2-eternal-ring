#include "common.h"
#include "sound/sound_w47_e.h"

void sound_w47_e_build_item_list(void) {
    s32 i;
    s32 entry_count;

    for (i = 0; i < 0x80; i++) {
        SoundW47ERingMenuListEntry *list = ring_menu_list_entries;
        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    entry_count = 0;
    for (i = 0; i < 0x80; i++) {
        if (item_icon_flags[i] != 0) {
            ring_menu_list_entries[entry_count].slot_id = i;
            ring_menu_list_entries[entry_count].quantity = (u8)item_icon_flags[i];
            ring_menu_list_entries[entry_count].category = item_category_table[i].category;
            entry_count++;
        }
    }
    ring_menu_entry_count = entry_count;
}

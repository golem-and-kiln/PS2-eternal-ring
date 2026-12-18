/* Ring menu list builder (0x00165EA8). */
#include "common.h"
#include "sound/sound_w49_a.h"

void sound_w49_a_build_ring_list(s32 mode) {
    s32 i;
    s32 entry_count;
    s32 equipped;

    for (i = 0; i < 0x80; i++) {
        SoundW49AMenuListEntry *list = ring_menu_list_entries;
        list[i].slot_id = 0;
        list[i].quantity = 0;
        list[i].category = 0;
    }

    entry_count = 0;
    for (i = 0; i < 0x10; i++) {
        if (((s8 *)ring_icon_flags)[i] != 0) {
            equipped = 0;
            if (mode == 1) {
                equipped = (player_render_work.equipped_slot == i) ? mode : 0;
            }
            if (equipped != ((s8 *)ring_icon_flags)[i]) {
                ring_menu_list_entries[entry_count].slot_id = i;
                ring_menu_list_entries[entry_count].quantity = ((u8 *)ring_icon_flags)[i] - equipped;
                ring_menu_list_entries[entry_count].category = 6;
                entry_count++;
            }
        }
    }
    ring_menu_entry_count = entry_count;
}

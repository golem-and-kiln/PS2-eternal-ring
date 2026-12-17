/* Ring menu list builder for sound/ring slice (0x00165EA8). */
#ifndef ER_SOUND_SOUND_W49_A_H
#define ER_SOUND_SOUND_W49_A_H

#include "common.h"

typedef struct {
    u8 category; /* 0x00 */
    u8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} SoundW49AMenuListEntry;

typedef struct {
    u8 pad_00[0x172]; /* 0x000 */
    u8 equipped_slot; /* 0x172 */
    u8 pad_173[0x4D]; /* 0x173 */
} SoundW49ARenderWork;

extern SoundW49ARenderWork player_render_work;
extern u32 ring_icon_flags[];
extern SoundW49AMenuListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;

void sound_w49_a_build_ring_list(s32 mode);

#endif

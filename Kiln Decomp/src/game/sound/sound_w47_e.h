#ifndef ER_SOUND_SOUND_W47_E_H
#define ER_SOUND_SOUND_W47_E_H

#include "common.h"

typedef struct {
    u8 category; /* 0x00 */
    u8 slot_id;  /* 0x01 */
    u8 quantity; /* 0x02 */
    u8 pad_03;   /* 0x03 */
} SoundW47ERingMenuListEntry;

typedef struct {
    u8 category;  /* 0x00 */
    u8 pad_01[3]; /* 0x01 */
} SoundW47EItemCategoryEntry;

extern s8 item_icon_flags[];
extern SoundW47EItemCategoryEntry item_category_table[];
extern SoundW47ERingMenuListEntry *ring_menu_list_entries;
extern s32 ring_menu_entry_count;

void sound_w47_e_build_item_list(void);

#endif

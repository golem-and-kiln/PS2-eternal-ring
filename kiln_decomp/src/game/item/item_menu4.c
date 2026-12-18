/* Spell extra scratch buffer reset helper. */
#include "common.h"
#include "item/item_menu.h"

extern void Memory_ZeroWords(void *dst, s32 word_count);

void menu_spell_clear_extra(MenuSpellSlot *spell) {
    Memory_ZeroWords(spell->extra, 8);
}

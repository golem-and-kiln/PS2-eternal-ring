/* Spell color palette scaling and zero-stub helpers. */
#include "common.h"
#include "item/item_menu.h"

s32 menu_spell_return_zero(void) {
    return 0;
}

void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale) {
    MenuColorEntry *entry;
    f32 comp;

    entry = &map_spell_trail_palette[palette_index];
    comp = entry->red * scale;
    if (comp > 255.0f) {
        comp = 255.0f;
    }
    dst_color[0] = comp;

    comp = entry->green * scale;
    if (comp > 255.0f) {
        comp = 255.0f;
    }
    dst_color[1] = comp;

    comp = entry->blue * scale;
    if (comp > 255.0f) {
        comp = 255.0f;
    }
    dst_color[2] = comp;
}

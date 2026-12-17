/* Ring menu texture table initialization, state stepping, list filtering, and VRAM uploads. */
#include "common.h"
#include "ring/ring_menu_setup.h"
#include "eeregs.h"
#include <libgraph.h>
#include <eekernel.h>
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wbuiltin-requires-header"
#pragma clang diagnostic ignored "-Wincompatible-library-redeclaration"
#endif
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

u8 *ring_init_tex_table(u8 *tex_archive) {
    s32 i;
    RingMenuTexEntry *entries;

    entries = (RingMenuTexEntry *)tex_archive;
    for (i = 0x7F; i >= 0; i--) {
        ring_tex_entries[i] = &entries[i];
    }
    ring_tex_data_base = tex_archive + 0x800;
    return ring_tex_data_base;
}

void ring_open_menu(s32 mode, void *menu_buf) {
    s32 i;
    s32 init_cursor_y;
    s8 *magic_levels;
    u8 *buf_bytes;

    ring_menu_open_mode = mode;
    item_menu_icon_enabled = 1;
    if (mode == 0) {
        ring_menu_work.state = 1;
        ring_menu_work.result = 0;
        ring_menu_work.frame_count = 0;
        ring_menu_work.step = 0;
    }
    if (mode == 1) {
        ring_menu_work.state = 0x16;
        ring_menu_work.result = 0;
        ring_menu_work.frame_count = 0;
        ring_menu_work.step = 0;
    }
    if (mode == 2) {
        ring_menu_work.state = 0x14;
        ring_menu_work.step = 8;
        ring_menu_work.result = 0;
        ring_menu_work.frame_count = 0;
    }

    init_cursor_y = ring_menu_work.page_index * 0x10 + 0x70;
    item_cursor_pos_x = -0x80;
    item_cursor_pos_y = init_cursor_y;
    item_cursor_target_x = -0x80;
    item_cursor_target_y = init_cursor_y;
    item_altar_ui_flag = 0;

    item_shop_gems_owned = 0;
    magic_levels = (s8 *)magic_level_table;
    for (i = 0; i < 0x40; i++) {
        item_shop_gems_owned += magic_levels[i];
    }

    for (i = 7; i >= 0; i--) {
        ring_menu_work.equip_slots[i] = 0;
    }

    ring_menu_buffer = (RingMenuWorkBuffer *)menu_buf;
    buf_bytes = (u8 *)menu_buf;
    for (i = 0; i <= 0xA1FF; i++) {
        buf_bytes[i] = 0;
    }

    ring_menu_list_entries = ring_menu_buffer->list_items;
    libdev_recalc_player_elem_stats();
    item_act_g_reset_cd_req();
    item_act_g_play_cancel_sfx(1);
}

s32 ring_step_menu(void) {
    s32 i;

    ring_menu_work.pending_slot = -1;
    ring_menu_state_handlers[ring_menu_work.state](-1);
    if (ring_menu_work.result >= 0) {
        if (item_menu_icon_enabled != 0) {
            item_update_and_draw_cursor();
        }
        ring_draw_menu_prompts();
        if ((pad_buttons_held.raw & 1) != 0 && (pad_buttons_pressed & 1) != 0) {
            item_act_g_noop_b();
        }
        ring_menu_work.frame_count += 1;
    }

    for (i = 0; i < 8; i++) {
        game_work_state.menu_elem_levels[i] = game_work_state.elem_levels[i];
    }

    Sound_StepAndPollBgm();
    return ring_menu_work.result;
}

void ring_build_filtered_list(s32 target_category, s32 exclude_equipped) {
    s32 i;
    s32 j;
    s32 entry_count;
    s32 equipped_count;
    s8 *owned_counts;
    RingMenuSpellEntry *entry;

    for (i = 0; i < 0x80; i++) {
        RingMenuListSlot *list = ring_menu_list_entries;
        list[i].category = 0;
        list[i].slot_id = 0;
        list[i].quantity = 0;
    }

    entry_count = 0;
    owned_counts = (s8 *)ring_owned_counts;
    for (i = 0; i < 0x80; i++) {
        if (owned_counts[i] != 0) {
            entry = (RingMenuSpellEntry *)(spell_entry_table + (i << 8));
            if (entry->category == target_category) {
                equipped_count = 0;
                if (exclude_equipped == 1) {
                    for (j = 0; j < 0xA; j++) {
                        if (equipped_spell_slots[j] == i) {
                            equipped_count += 1;
                        }
                    }
                }
                if (equipped_count != owned_counts[i]) {
                    ring_menu_list_entries[entry_count].slot_id = i;
                    ring_menu_list_entries[entry_count].quantity = (u8)owned_counts[i] - equipped_count;
                    ring_menu_list_entries[entry_count].category = item_get_ring_category(i);
                    entry_count += 1;
                }
            }
        }
    }
    ring_menu_entry_count = entry_count;
}

void ring_update_equipped_names(void) {
    s32 i;
    u8 ring_id;
    RingMenuSpellEntry *entry;

    for (i = 0; i < 5; i++) {
        ring_id = equipped_spell_slots[i];
        if (ring_id == 0) {
            sprintf((char *)ring_magic_ring_names[i], (const char *)ring_empty_name_fmt, spell_entry_table);
        } else {
            entry = (RingMenuSpellEntry *)(spell_entry_table + ((u32)ring_id << 8));
            sprintf((char *)ring_magic_ring_names[i], (const char *)ring_entry_name_fmt, entry->name);
        }
    }

    for (i = 0; i < 5; i++) {
        ring_id = game_work_state.equipped_attr_rings[i];
        if (ring_id == 0) {
            sprintf((char *)ring_attr_ring_names[i], (const char *)ring_empty_name_fmt, spell_entry_table);
        } else {
            entry = (RingMenuSpellEntry *)(spell_entry_table + ((u32)ring_id << 8));
            sprintf((char *)ring_attr_ring_names[i], (const char *)ring_entry_name_fmt, entry->name);
        }
    }
}

void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr) {
    sceGsLoadImage load_img;
    RingMenuTexEntry *tex_entry;
    s32 target_vram;
    s32 target_clut;
    s32 buf_width;

    Texture_SendTexFlush();
    tex_entry = ring_tex_entries[tex_id];
    target_vram = (vram_addr != 0) ? vram_addr : 0x2640;
    target_clut = (clut_addr == 0) ? 0x3C40 : clut_addr;

    buf_width = (tex_entry->width >= 0 ? tex_entry->width : tex_entry->width + 0x3F) >> 6;
    if (((u16)tex_entry->width & 0x3F) != 0) {
        buf_width += 1;
    }

    sceGsSetDefLoadImage(&load_img, (s16)target_vram, (s16)buf_width, 0x13, 0, 0, tex_entry->width, tex_entry->height);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, ring_tex_data_base + tex_entry->pixel_offset);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    sceGsSetDefLoadImage(&load_img, (s16)target_clut, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, ring_tex_data_base + tex_entry->clut_offset);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void ring_upload_stage_tex_page(s32 unused_param, s32 page_idx) {
    sceGsLoadImage load_img;

    (void)unused_param;
    Texture_SendTexFlush();
    sceGsSetDefLoadImage(&load_img, 0x2640, 4, 0x13, 0, 0, 0x100, 0x100);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, stage_asset_buf_a + (page_idx << 16) + 0x800);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    sceGsSetDefLoadImage(&load_img, 0x3C40, 1, 0, 0, 0, 0x10, 0x10);
    FlushCache(0);
    sceGsExecLoadImage(&load_img, stage_asset_buf_a + (page_idx << 10));
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void ring_draw_shaded_quad(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 shade) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    gfx_set_gs_alpha(2, 0, 0, 1, 0, 1);
    tex_uv[0] = 0.01f;
    tex_uv[1] = 0.01f;
    tex_uv[2] = 0.5f;
    tex_uv[3] = 0.5f;
    ring_upload_menu_texture(3, 0, 0);

    rgba[0] = shade;
    rgba[1] = shade;
    rgba[2] = shade;
    rgba[3] = 0x80;

    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][0] = (pos_x + width + 0x6C0) * 16;
    coords[1][1] = (pos_y + height + 0x790) * 16;
    coords[1][2] = 0;
    coords[1][3] = 0;

    item_gfx_draw_sprite_quad(rgba, coords, 0x400788055530A640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

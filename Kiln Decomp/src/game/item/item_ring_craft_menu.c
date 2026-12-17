/* Ring crafting altar menu initialization, root navigation, and magic preview rendering. */
#include "common.h"
#include "eeregs.h"
#include "item/item_ring_craft_menu.h"

void item_draw_magic_preview(s32 magic_id) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];

    if (item_act_g_poll_cd_read() != magic_id + 0x10) {
        return;
    }

    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = 0x80;
    rgba[1] = 0x80;
    rgba[2] = 0x80;
    rgba[3] = 0x80;
    tex_uv[0] = 0.001f;
    tex_uv[1] = 0.001f;
    tex_uv[2] = 0.999f;
    tex_uv[3] = 0.999f;

    ring_upload_stage_tex_page(magic_id, 0);
    coords[0][0] = 0x7000;
    coords[0][1] = 0x7D00;
    coords[1][0] = 0x8000;
    coords[1][1] = 0x8500;
    item_gfx_draw_sprite_quad(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }

    ring_upload_stage_tex_page(magic_id, 1);
    coords[0][0] = 0x8000;
    coords[0][1] = 0x7D00;
    coords[1][0] = 0x9000;
    coords[1][1] = 0x8500;
    item_gfx_draw_sprite_quad(rgba, coords, 0x4007880621312640ULL, tex_uv, 0x302B4000, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

u8 *item_ring_craft_menu_init(u8 *icon_tex_buf, u8 *menu_buf) {
    s32 cursor_y;
    s32 i;
    u32 byte_idx;
    u8 *clear_cursor;

    item_cursor_pos_x = -0x80;
    item_altar_ui_flag = 0;
    cursor_y = ring_menu_work.page_index * 0x10 + 0x70;
    item_menu_icon_enabled = 1;
    item_cursor_pos_y = cursor_y;
    ring_menu_work.frame_count = 0;
    ring_menu_work.step = 0;
    ring_menu_work.result = 0;
    item_tex_state = (ItemRingCraftMenuState *)&entity_altar_craft_mode;
    item_cursor_target_x = -0x80;
    item_cursor_target_y = cursor_y;

    for (i = 5; i >= 0; i--) {
        item_altar_gem_slot_ptrs[i] = &entity_altar_gem_slots[i];
    }

    item_tex_state->icon_tex_buf = icon_tex_buf;
    item_tex_state->fade_alpha = 0;
    item_tex_state->state = 0;
    item_tex_state->slot_state = 0;
    item_tex_state->frame_count = 0;
    item_tex_state->step = 0;
    item_tex_state->upload_active = 0;

    for (i = 0; i < 6; i++) {
        item_altar_gem_slot_ptrs[i]->active = 0;
        item_altar_gem_slot_ptrs[i]->slot_timer = 0;
    }

    item_act_c_clear_ring_slots();
    item_act_d_reset_menu_slots();

    item_shop_gems_owned = 0;
    for (i = 0; i < 0x40; i++) {
        item_shop_gems_owned += magic_level_table[i];
    }

    ring_menu_buffer = (ItemRingCraftMenuBuffer *)menu_buf;
    clear_cursor = menu_buf;
    for (byte_idx = 0; byte_idx <= 0xA1FFU; byte_idx++) {
        *clear_cursor++ = 0;
    }

    ring_menu_list_entries = ring_menu_buffer->list_items;
    item_tex_state->magic_tex_buf = stage_asset_buf_a;
    libdev_recalc_player_elem_stats((s16 *)item_tex_state);
    item_act_g_reset_cd_req();
    return menu_buf + 0x20000;
}

s32 item_ring_craft_menu_update(void) {
    if (item_tex_state->fade_alpha != 0) {
        ring_draw_shaded_quad(0, 0, 0x280, 0xE0, item_tex_state->fade_alpha);
    }

    switch (item_tex_state->state) {
        case 0:
            if (item_tex_state->slot_state == 0) {
                effect_open_config_menu(0x14, 0);
            }
            item_ring_craft_menu_root();
            break;
        case 1:
            item_ring_craft_step_create();
            break;
        case 2:
            item_ring_craft_step_extract();
            break;
        case 0xA:
            item_ring_craft_step_swap();
            break;
        case 0xB:
            item_ring_craft_step_confirm();
            break;
        case 3:
            item_step_ring_catalog_menu();
            break;
        case 0x3E7:
            return -1;
        default:
            break;
    }

    ring_menu_work.frame_count++;
    item_tex_state->frame_count++;
    return 0;
}

void item_ring_craft_menu_root(void) {
    s32 choice;
    s32 sub_choice;
    s32 base_y;
    s32 anim_y;
    s32 anim_x;
    s32 step_offset;
    s32 i;

    item_tex_state->slot_state++;
    if (item_tex_state->slot_state < 0x11 && item_tex_state->fade_alpha != 0x50) {
        item_tex_state->fade_alpha = item_tex_state->slot_state * 5;
    }
    if (item_tex_state->close_flag == -1 && item_tex_state->fade_alpha > 0) {
        item_tex_state->fade_alpha -= 5;
    }

    if (item_tex_state->sub_state == 0) {
        choice = effect_update_config_menu(0x14, item_tex_state->close_flag);
        if (choice == 0) {
            item_act_c_clear_ring_slots();
            item_tex_state->state = 0x3E7;
            return;
        }
        if (choice == 9) {
            item_act_a_set_cursor_target(-0x80, 0x80, 0x10);
            item_tex_state->close_flag = -1;
        } else if (choice & 0x100) {
            sub_choice = choice & 0xFF;
            item_tex_state->sub_anim_step = 0;
            switch (sub_choice) {
                case 0:
                    item_tex_state->sub_state = 1;
                    item_tex_state->selected_mode = 0;
                    break;
                case 1:
                    item_tex_state->selected_mode = 1;
                    item_tex_state->sub_state = 1;
                    break;
                case 2:
                    item_tex_state->selected_mode = sub_choice;
                    item_tex_state->sub_state = 1;
                    break;
                case 3:
                    item_ring_menu_action_flag = 1;
                    break;
            }
        }
    }

    if (item_tex_state->sub_state == 1) {
        base_y = item_tex_state->selected_mode * 0x10;
        anim_x = item_tex_state->sub_anim_step * 0x15;
        step_offset = ((-6 - base_y) * item_tex_state->sub_anim_step) / 8 + 0x10;
        anim_y = base_y + step_offset;
        item_draw_menu_bar(anim_x + 0x20, anim_y, 0x80, effect_config_menus[0x14].width, 0);
        item_draw_font_text_blend(anim_x + 0x3C, anim_y + 2, effect_config_menus[0x14].labels[item_tex_state->selected_mode]);

        item_tex_state->sub_anim_step++;
        if (item_tex_state->sub_anim_step >= 9) {
            item_tex_state->state = item_tex_state->selected_mode + 1;
            if (item_tex_state->state == 4) {
                item_tex_state->state = 0x3E7;
            }
            if (item_tex_state->state == 3) {
                for (i = 3; i >= 0; i--) {
                    item_ring_owned_mask[i] = 0;
                }
                for (i = 0; i < 0x80; i++) {
                    if (ring_owned_counts[i] != 0) {
                        item_ring_owned_mask[i >> 5] |= 1U << (i & 0x1F);
                    }
                }
            }
            item_act_c_clear_ring_slots();
            item_act_d_reset_menu_slots();
        }
    }
}

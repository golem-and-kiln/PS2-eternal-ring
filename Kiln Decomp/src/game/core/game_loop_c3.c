/* Render mask setup and accompanying no-op stub. */
#include "common.h"
#include "core/game_loop_c.h"

void game_loop_c_noop_d(void) {
}

void game_loop_c_set_render_masks(void) {
    switch (pad_button_layout_type[0]) {
    case 0:
        player_render_work.mask_174 = 0x10;
        player_render_work.mask_178 = 0x40;
        player_render_work.mask_17C = 0x80;
        player_render_work.mask_180 = 0x20;
        player_render_work.mask_184 = 0x400;
        player_render_work.mask_188 = 0x100;
        player_render_work.mask_18C = 0x800;
        player_render_work.mask_190 = 0x200;
        break;
    case 1:
        player_render_work.mask_174 = 0x10;
        player_render_work.mask_178 = 0x40;
        player_render_work.mask_17C = 0x80;
        player_render_work.mask_180 = 0x20;
        player_render_work.mask_184 = 0x200;
        player_render_work.mask_188 = 0x400;
        player_render_work.mask_18C = 0x800;
        player_render_work.mask_190 = 0x100;
        break;
    case 2:
        player_render_work.mask_174 = 0x10;
        player_render_work.mask_178 = 0x40;
        player_render_work.mask_17C = 0x400;
        player_render_work.mask_180 = 0x800;
        player_render_work.mask_184 = 0x80;
        player_render_work.mask_188 = 0x100;
        player_render_work.mask_18C = 0x20;
        player_render_work.mask_190 = 0x200;
        break;
    case 3:
        player_render_work.mask_174 = 0x10;
        player_render_work.mask_178 = 0x40;
        player_render_work.mask_17C = 0x200;
        player_render_work.mask_180 = 0x800;
        player_render_work.mask_184 = 0x80;
        player_render_work.mask_188 = 0x400;
        player_render_work.mask_18C = 0x20;
        player_render_work.mask_190 = 0x100;
        break;
    }
}

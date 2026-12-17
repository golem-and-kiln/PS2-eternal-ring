/* CD stream request helpers, no-op stubs, and sine-eased point interpolation. */
#include "common.h"
#include "item/item_act_g.h"

void item_act_g_play_cancel_sfx(s32 sfx_id) {
    sound_ops_a_play_se_simple(sfx_id, 0x3C0080);
}

void item_act_g_reset_cd_req(void) {
    item_cd_req.state = 0;
    item_cd_req.entry_id = 0;
}

void item_act_g_request_cd_read(s32 entry_id, void *dst_buf) {
    item_cd_req.entry_id = entry_id;
    if (cd_archive_state.active_entry == 0) {
        item_cd_req.dst_buf = dst_buf;
        item_cd_req.state = 2;
        save_cd_read_entry(entry_id, (s8 *)dst_buf, 0, 0);
        return;
    }
    item_cd_req.dst_buf = dst_buf;
    item_cd_req.state = 1;
}

s32 item_act_g_poll_cd_read(void) {
    s32 result;

    result = 0;
    switch (item_cd_req.state) {
    case 0:
        result = item_cd_req.entry_id;
        break;
    case 1:
        if (cd_archive_state.active_entry == 0) {
            item_cd_req.state = 2;
            save_cd_read_entry(item_cd_req.entry_id, (s8 *)item_cd_req.dst_buf, 0, 0);
        }
        break;
    case 2:
        if (cd_archive_state.active_entry == 0 && cd_archive_state.last_completed == item_cd_req.entry_id + 1) {
            item_cd_req.state = 0;
            result = item_cd_req.entry_id;
        }
        break;
    }
    return result;
}

void item_act_g_noop_a(void) {
}

void item_act_g_noop_b(void) {
}

void item_act_g_interp_point(ItemActGInterp *interp) {
    f32 step_weight;
    f32 delta_x;
    f32 delta_y;
    f32 start_x;
    f32 start_y;

    if (interp->duration <= interp->step) {
        interp->cur_x = interp->end_x;
        interp->cur_y = interp->end_y;
        return;
    }
    start_x = (f32)interp->start_x;
    start_y = (f32)interp->start_y;
    delta_x = (f32)interp->end_x - start_x;
    delta_y = (f32)interp->end_y - start_y;
    step_weight = sinf(((f32)interp->step * 1.5707963f) / (f32)interp->duration);
    interp->cur_x = (s32)(start_x + (delta_x * step_weight));
    interp->cur_y = (s32)(start_y + (delta_y * step_weight));
}

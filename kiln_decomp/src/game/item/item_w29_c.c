#include "common.h"
#include "item/item_w29_c.h"
#include <stdint.h>

void item_w29_c_load_stage_data(void *dst_buf, s32 stage_id) {
    save_cd_read_entry(stage_id + 0x320, dst_buf, 0, 1);
}

void item_w29_c_init_stage_model(ItemW29CModelInstance *model, u8 *model_buf, s32 anim_slot) {
    volatile u8 reserved[0x80];
    u8 *tex_data;

    (void)reserved;
    player_render_work.model_data = model_buf;
    tex_data = core_w28_a_bind_anim_pack_static(gfx_bind_omd_model(model_buf + 0x100, model, 1), model);
    player_weapon_hit_verts = tex_data;
    Texture_UploadTable(tex_data, 1);
    core_w29_a_set_packet_prim_bits(model, model->tex_param, 0xC0000);
    model->scale[2] = 1.0f;
    model->scale[1] = 1.0f;
    model->scale[0] = 1.0f;
    player_render_work.anim_slot = (s8)anim_slot;
    tex_ops_a_select_anim_slot((s32)(uintptr_t)model, 0);
    Texture_SendTexFlush();
}

void item_w29_c_load_se_voice_bank(void) {
    volatile u8 reserved[0x10];
    ItemW29CVoicePack *pack;

    (void)reserved;
    pack = (ItemW29CVoicePack *)(uintptr_t)((memory_main_pool_addr & 0xFFFFFF00U) + 0x100);
    save_cd_read_entry(2, pack, 0, 1);
    FlushCache(0);
    bgm_driver_state->voice_se = SoundDriver_LoadVoice(
        4,
        (s32)(uintptr_t)((u8 *)pack + pack->header_offset),
        pack->header_size,
        (s32)(uintptr_t)((u8 *)pack + pack->sample_offset),
        pack->sample_size,
        0
    );
    while (SoundDriver_StepUpload() == 0) {
    }
    while (SoundDriver_IsTransferDone(0) == 0) {
    }
    SoundDriver_ResendVoiceSamples(bgm_driver_state->voice_se, 0);
    while (SoundDriver_StepUpload() == 0) {
    }
    while (SoundDriver_IsTransferDone(0) == 0) {
    }
    bgm_driver_state->current_slot = -1;
    FlushCache(0);
    SoundDriver_FreeSampleBuffer(bgm_driver_state->voice_se);
    FlushCache(0);
}

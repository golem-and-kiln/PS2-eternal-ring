#include "item/item_ops.h"

void Sound_QueueBgmPack(s32 bgm_id, BgmPackHeader *pack_header) {
    bgm_pending_id = bgm_id;
    bgm_pack_header = pack_header;
    bgm_load_step = 1;
    bgm_transfer_substep = 0;
    bgm_voice_upload_substep = 0;
}

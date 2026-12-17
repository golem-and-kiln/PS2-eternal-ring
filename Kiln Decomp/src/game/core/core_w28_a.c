/* Static animation pack binding helper. */
#include "common.h"
#include "core/core_w28_a.h"

u8 *core_w28_a_bind_anim_pack_static(u8 *data, CoreW28AModelInstance *model) {
    CoreW28AAnimPackHeader *pack;
    CoreW28AAnimPackHeader *pack_loop;
    u8 *cursor;
    u32 i;

    i = 0;
    pack = (CoreW28AAnimPackHeader *)data;
    cursor = data;
    pack_loop = (CoreW28AAnimPackHeader *)cursor;
    cursor += sizeof(CoreW28AAnimPackHeader);
    cursor += pack->anim_count * sizeof(CoreW28AAnimPackEntry);
    model->anim = &core_static_model_anim_state;
    Memory_ZeroWords(&core_static_model_anim_state, sizeof(CoreW28AAnimState) / sizeof(u32));
    if (pack->anim_count != 0) {
        do {
            i++;
            cursor = gfx_bind_static_anim_clip(cursor, model);
        } while (i < pack_loop->anim_count);
    }
    return cursor;
}

/* Block copy and model part lookup helpers. */
#include "common.h"
#include "item/item_w44_c.h"

void item_w44_c_copy_block64(ItemW44CBlock64 *src, ItemW44CBlock64 *dst) {
    *dst = *src;
}

s32 item_w44_c_find_active_part(ItemW44CPartModel *model) {
    u16 count = model->part_count;
    s32 i = 0;
    u8 *state_ptr;

    if (count != 0) {
        state_ptr = &model->parts->part_state;
        do {
            if (*state_ptr == 1) {
                return i & 0xFFFF;
            }
            i++;
            state_ptr += sizeof(ItemW44CModelPart);
        } while (i < count);
    }
    return 0x270F;
}

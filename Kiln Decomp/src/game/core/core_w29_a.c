/* Model packet TEX0 context-2 and primitive bitfield patching helpers. */
#include "common.h"
#include "core/core_w29_a.h"

void core_w29_a_set_packet_tex0_context2(CoreW29AModelInstance *model, u8 *packet_data, s64 tex0) {
    u8 unused_stack[0x80];
    u8 *cursor;
    s32 i;
    s32 strip_count;
    s32 vert_count;

    (void)unused_stack;
    cursor = packet_data;
    i = 0;
    if (model->mesh_count != 0) {
        s32 mesh_count = model->mesh_count;

        do {
            cursor += 0x30;
            strip_count = model->omd_slots[i].strip_count;
            do {
                s32 tag_word = ((CoreW29AStripTag *)cursor)->tag_word;

                strip_count--;
                cursor += 0x30;
                ((CoreW29AStripTex0 *)cursor)->tex0 = tex0;
                vert_count = ((s32)(tag_word & 0xEFFFFFFF) - 5) / 4;
                cursor += 8;
                ((CoreW29AStripReg *)cursor)->reg = 7;
                cursor += 8;
                ((CoreW29AStripReg *)cursor)->reg = GS_REG_TEX1_2;
                cursor += 0x40;
                cursor += vert_count * 0x40;
                cursor += 0x10;
            } while (strip_count != 0);
            i++;
        } while (i < mesh_count);
    }
}

void core_w29_a_set_packet_prim_bits(CoreW29AModelInstance *model, u8 *packet_data, s32 prim_bits) {
    u8 *cursor;
    s32 i;
    s32 strip_count;
    s32 tag_word;
    u32 vert_count;

    cursor = packet_data;
    i = 0;
    if (model->mesh_count != 0) {
        CoreW29AOmdSlot *omd_slots = model->omd_slots;
        s32 mesh_count = model->mesh_count;

        do {
            cursor += 0x30;
            strip_count = omd_slots[i].strip_count;
            do {
                tag_word = ((CoreW29AStripTag *)cursor)->tag_word;
                strip_count--;
                cursor += 0x74;
                vert_count = (u32)((tag_word & 0xEFFFFFFF) - 5) >> 2;
                ((CoreW29AStripBits *)cursor)->bits = (((CoreW29AStripBits *)cursor)->bits & 0xFC07FFFF) | prim_bits;
                cursor += 0xC;
                cursor += vert_count * 0x40;
                cursor += 0x10;
            } while (strip_count != 0);
            i++;
        } while (i < mesh_count);
    }
}

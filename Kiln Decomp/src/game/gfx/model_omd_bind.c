/* OMD hierarchy slot binding helpers and OP2 file loader entry. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include <stdint.h>
#include <stdio.h>

u8 *Model_BindSubOmd(u8 *data, ModelInstance *model) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    model->sub_omd_slots = (ModelOmdSlot *)cursor;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    model->part_defs = (ModelPartDef *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->sub_packet_end = cursor;
    return data + header->total_size;
}

u8 *Model_LoadOmdHeaderOnlyFile(char *filename, u8 *buf, ModelInstance *model, s32 unused) {
    if (System_GuardCheckStubA((s32)(uintptr_t)filename, (char *)buf) != 0) {
        printf(model_load_filename_fmt, filename);
        printf("%s", str_cannot_read_omd_file);
        return buf;
    }
    return Model_BindOmdHeaderOnly(buf, model, unused);
}

u8 *Model_BindOmdHeaderOnly(u8 *data, ModelInstance *model, s32 unused) {
    ModelOmdHeader *header = (ModelOmdHeader *)data;
    u8 *cursor = data + sizeof(ModelOmdHeader);

    (void)unused;
    model->omd_slots = (ModelOmdSlot *)cursor;
    model->part_count = header->part_count;
    model->mesh_count = model->part_count;
    cursor += model->part_count * sizeof(ModelOmdSlot);
    model->part_defs = (ModelPartDef *)cursor;
    model->render_flags |= 0x8000;
    cursor += model->part_count * sizeof(ModelPartDef);
    model->omd_packet_end = cursor;
    return data + header->total_size;
}

u8 *Model_LoadOp2File(char *filename, u8 *buf, ModelInstance *model) {
    if (System_GuardCheckStubA((s32)(uintptr_t)filename, (char *)buf) != 0) {
        printf(model_load_filename_fmt, filename);
        printf("Cannot Read OP2 File\n");
    }
    return gfx_bind_op2_model(buf, model);
}

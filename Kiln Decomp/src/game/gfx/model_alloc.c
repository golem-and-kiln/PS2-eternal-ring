/* Model part node arena allocation, transform reset, and OMD file loader entry. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include <stdint.h>
#include <stdio.h>

u8 *Model_AllocPartNodes(u8 *arena_ptr, ModelInstance *model) {
    sceVu0FVECTOR default_color = { 128.0f, 128.0f, 128.0f, 255.0f };
    u32 unaligned;

    (void)default_color;
    unaligned = (u32)(uintptr_t)arena_ptr & 0xF;
    if (unaligned != 0) {
        arena_ptr += 0x10 - unaligned;
    }
    model->part_nodes = (ModelPartNode *)arena_ptr;
    arena_ptr += model->part_count * sizeof(ModelPartNode);
    return arena_ptr;
}

void Model_ResetTransform(ModelInstance *model) {
    model->pos[0] = 0.0f;
    model->pos[1] = 0.0f;
    model->pos[2] = 0.0f;
    model->pos[3] = 1.0f;
    model->rot[0] = 0.0f;
    model->rot[1] = 0.0f;
    model->rot[2] = 0.0f;
    model->rot[3] = 1.0f;
}

u8 *Model_LoadOmdFile(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)(uintptr_t)filename, (char *)buf) != 0) {
        printf(model_load_filename_fmt, filename);
        printf("%s", str_cannot_read_omd_file);
        return buf;
    }
    return gfx_bind_omd_model(buf, model, skip_alloc);
}

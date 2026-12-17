/* Guarded TP2 model file loader entry point. */
#include "gfx/model_load.h"
#include "core/guard_stubs.h"
#include <stdint.h>
#include <stdio.h>

u8 *Model_LoadTp2File(char *filename, u8 *buf, ModelInstance *model, s32 skip_alloc) {
    if (System_GuardCheckStubA((s32)(uintptr_t)filename, (char *)buf) != 0) {
        printf(model_load_filename_fmt, filename);
        printf("Cannot Read TP2 File\n");
        return buf;
    }
    return gfx_bind_tp2_model(buf, model, skip_alloc);
}

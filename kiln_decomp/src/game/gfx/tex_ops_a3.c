/* Guarded animation pack binding wrapper. */
#include "common.h"
#include "gfx/tex_ops_a.h"

u8 *tex_ops_a_bind_anim_pack_guarded(s32 guard_flag, u8 *data, TexOpsAModelInstance *model, s32 relocate) {
    if (System_GuardCheckStubA(guard_flag, data) != 0) {
        printf("%s", (const char *)str_cannot_read_mix_file);
        return data;
    }
    return gfx_bind_anim_pack(data, model, relocate);
}

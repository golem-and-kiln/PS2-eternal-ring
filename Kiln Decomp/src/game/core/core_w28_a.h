/* Static animation pack binding helper. */
#ifndef ER_CORE_CORE_W28_A_H
#define ER_CORE_CORE_W28_A_H

#include "common.h"

typedef struct {
    u32 anim_count; /* 0x00 */
    u32 pad_04[3];  /* 0x04 */
} CoreW28AAnimPackHeader; /* 0x10 */

typedef struct {
    u32 offset;    /* 0x00 */
    u32 pad_04[3]; /* 0x04 */
} CoreW28AAnimPackEntry; /* 0x10 */

typedef struct {
    u8 pad_00[0x110]; /* 0x000 */
} CoreW28AAnimState;  /* 0x110 */

typedef struct {
    u8 pad_00[0xE4];         /* 0x00 */
    CoreW28AAnimState *anim; /* 0xE4 */
} CoreW28AModelInstance;

extern CoreW28AAnimState core_static_model_anim_state;

// match: s32 return preserves caller register allocation ($v1) in core_w28_a_bind_anim_pack_static
extern s32 Memory_ZeroWords(void *dst, s32 word_count);
extern u8 *gfx_bind_static_anim_clip(u8 *data, CoreW28AModelInstance *model);

u8 *core_w28_a_bind_anim_pack_static(u8 *data, CoreW28AModelInstance *model);

#endif

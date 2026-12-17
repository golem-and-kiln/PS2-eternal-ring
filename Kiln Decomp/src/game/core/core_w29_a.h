/* Model packet TEX0 context-2 and primitive bitfield patching helpers. */
#ifndef ER_CORE_CORE_W29_A_H
#define ER_CORE_CORE_W29_A_H

#include "common.h"
#include "gfx/gs.h"

typedef struct {
    u8 pad_00[0x0A];   /* 0x00 */
    u16 strip_count;   /* 0x0A */
    u32 pad_0C;        /* 0x0C */
} CoreW29AOmdSlot;     /* 0x10 */

typedef struct {
    u8 pad_00[0x06];           /* 0x00 */
    u16 mesh_count;            /* 0x06 */
    u8 pad_08[0xE8];           /* 0x08 */
    CoreW29AOmdSlot *omd_slots; /* 0xF0 */
} CoreW29AModelInstance;

typedef struct {
    s32 tag_word;      /* 0x00 */
} CoreW29AStripTag;

typedef struct {
    u64 tex0;          /* 0x00 */
} CoreW29AStripTex0;

typedef struct {
    u32 reg;           /* 0x00 */
} CoreW29AStripReg;

typedef struct {
    u32 bits;          /* 0x00 */
} CoreW29AStripBits;

void core_w29_a_set_packet_tex0_context2(CoreW29AModelInstance *model, u8 *packet_data, s64 tex0);
void core_w29_a_set_packet_prim_bits(CoreW29AModelInstance *model, u8 *packet_data, s32 prim_bits);

#endif

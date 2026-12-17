/* Pre-rendered movie playback wrappers for text sequences and ending staff roll. */
#include <stdint.h>
#include "common.h"
#include "core/game.h"
#include "core/memory.h"

extern char *Texture_UploadTable(char *base, s32 upload);
extern void Sound_ResetSpuAndReinit(void);
extern s32 Movie_PlayFile(const s8 *name, u32 buffer, u32 size, s32 allow_skip);

s32 Movie_PlayText0(void) {
    volatile u8 reserved[0xA0];

    (void)reserved;
    Memory_ZeroWords(&pad_report, 9);
    pad_buttons_held.raw = 0;
    Memory_ZeroWords(&pad_report, 9);
    pad_buttons_held.raw = 0;
    Movie_PlayFile((const s8 *)"TEXT0.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 1);
    Sound_ResetSpuAndReinit();
    Texture_UploadTable(tex_table_base_ptr, 1);
    return 0;
}

s32 Movie_PlayEndingStaff(void) {
    volatile u8 reserved[0xA0];

    (void)reserved;
    Memory_ZeroWords(&pad_report, 9);
    pad_buttons_held.raw = 0;
    Movie_PlayFile((const s8 *)"TEXT1.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 0);
    Sound_ResetSpuAndReinit();
    Memory_ZeroWords(&pad_report, 9);
    pad_buttons_held.raw = 0;
    Movie_PlayFile((const s8 *)"STAFF.PSS", (u32)(uintptr_t)(memory_main_pool_addr + 0x800000), 0xA00000, 0);
    Sound_ResetSpuAndReinit();
    return 0;
}

void Movie_UnusedStub(void) {
}

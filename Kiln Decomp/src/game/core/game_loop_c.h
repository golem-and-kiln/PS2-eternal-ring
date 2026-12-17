/* Effect slot clearing, stage hook wrappers, and render mask configuration. */
#ifndef ER_CORE_GAME_LOOP_C_H
#define ER_CORE_GAME_LOOP_C_H

#include "common.h"

typedef struct {
    u8 pad_00[0x174]; /* 0x000 */
    s32 mask_174;     /* 0x174 */
    s32 mask_178;     /* 0x178 */
    s32 mask_17C;     /* 0x17C */
    s32 mask_180;     /* 0x180 */
    s32 mask_184;     /* 0x184 */
    s32 mask_188;     /* 0x188 */
    s32 mask_18C;     /* 0x18C */
    s32 mask_190;     /* 0x190 */
} GameLoopCRenderWork;

extern GameLoopCRenderWork player_render_work;
extern u8 pad_button_layout_type[];
extern u32 memory_work_buf_primary[];

extern void Memory_ZeroWords(void *dst, s32 word_count);
extern void gfx_backup_framebuffer_vram(void);

void game_loop_c_clear_effect_slots(void);
void game_loop_c_noop_a(void);
void game_loop_c_noop_b(void);
void game_loop_c_call_stage_hook(void);
void game_loop_c_noop_c(void);
void game_loop_c_noop_d(void);
void game_loop_c_set_render_masks(void);

#endif

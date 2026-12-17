/* Core arena reconfiguration, pause/title menu loops, and CD archive loading screen. */
#ifndef ER_CORE_TITLE_PAUSE_MENU_H
#define ER_CORE_TITLE_PAUSE_MENU_H

#include "common.h"
#include "core/display.h"
#include "core/game.h"
#include "core/memory.h"
#include "core/tex_preload.h"
#include "debug/text_log.h"
#include "gfx/gs_state.h"
#include "gfx/sprite_draw.h"
#include "input/pad.h"
#include "input/pad_poll.h"
#include "ui/ui_ops.h"
#include <stdint.h>

#define TITLE_MENU_MC_WAIT_STEPS    5
#define TITLE_MENU_MC_MIN_FREE_KB   100
#define TITLE_MENU_IDLE_TIMEOUT     0x4B0
#define TITLE_MENU_LOGO_FRAMES      0x10E
#define TITLE_MENU_PAUSE_EXIT_LOAD  (-2)

extern u16 pad_debug_report_held;
extern char title_mc_ok_text[];
extern u32 menu_state_work_buf[];
extern u8 ring_pause_menu_buf[];

extern void McSave_DrawColoredPromptBox(const s8 *text, s32 text_y, s32 char_count);
extern s32 Movie_PlayFile(const s8 *name, u32 buffer, u32 size, s32 allow_skip);
extern void Sound_ResetSpuAndReinit(void);
extern void Sound_StepAndPollBgm(void);
extern void Texture_SendTexFlush(void);
extern void Vram_RestoreTexturePages(void);
extern void Vram_SaveTexturePages(void);
extern void core_w44_b_draw_menu_overlay(void);
extern void item_act_g_draw_element_icon(s32 elem_idx, s32 pos_x, s32 pos_y, s32 depth_z, s32 shade, s32 alpha);
extern void ui_mc_save_poll_card_slots(void *mc_work);
extern void ui_draw_prompt_box(s32 pos_x, s32 pos_y, s32 color, s32 width, s32 style, s32 alpha);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);

extern void core_draw_tex_sprite_ctx1(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void gfx_draw_textured_tri_spr(s32 *colors, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void gfx_draw_textured_sprite(s32 *color, SpriteVertex *verts, u64 tex0, f32 *tex_uv, u32 prim);
extern void gfx_set_gs_alpha(s32 mode, s32 alpha_a, s32 alpha_b, s32 alpha_c, s32 fix, s32 test_enable);
extern void ring_open_menu(s32 mode, void *menu_buf);
extern s32 ring_step_menu(void);
extern void effect_draw_menu_cursor(s32 pos_x, s32 pos_y, s32 style);

void Memory_ConfigureArenas(s32 reset_defaults);
s32 core_run_pause_menu(s32 mode);
s32 core_run_title_menu(s32 skip_intro);
s32 core_wait_cd_archive_loading(void);

#endif

/* 3D spatial sound effect triggers and status menu header/element stat UI helpers. */
#ifndef ER_SOUND_SOUND_SE_STATUS_UI_H
#define ER_SOUND_SOUND_SE_STATUS_UI_H

#include "common.h"
#include "core/game.h"
#include "sound/sound_ops_a.h"
#include "sound/sound_w49_i.h"

typedef struct {
    s16 resist_table[0x129]; /* 0x000 */
    u8 equip_data[0x20];     /* 0x252 */
} SoundPlayerBaseStats;

typedef struct {
    s16 preview_stats[16]; /* 0x0000 */
} SoundStatusMenuBuffer;

typedef struct {
    s32 state;           /* 0x000 */
    s32 step;            /* 0x004 */
    s32 frame_count;     /* 0x008 */
    s32 result;          /* 0x00C */
    s16 page_index;      /* 0x010 */
    u8 pad_012[0x7E];    /* 0x012 */
    s16 equip_slots[64]; /* 0x090 */
    s16 pending_slot;    /* 0x110 */
    u8 pad_112[0x42];    /* 0x112 */
} SoundStatusMenuWork;

extern SoundPlayerBaseStats sound_player_base_stats;
extern const char sound_element_stat_names[][0x10];
extern const char sound_stage_name_table[][0x18];
extern const char sound_fmt_stat_val[];
extern const char sound_fmt_stat_label[];
extern const char sound_stat_arrow_glyph[];
extern s32 current_stage_id;
extern SoundStatusMenuBuffer *ring_menu_buffer;
extern SoundStatusMenuWork ring_menu_work;

extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern s32 item_play_se_voice(void);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_draw_menu_window(s32 pos_x, s32 pos_y, s32 width, s32 height, s32 alpha);
extern void item_draw_small_font_text(s32 pos_x, s32 pos_y, const char *text, s32 color_idx, s32 scale);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void effect_draw_textured_quad_uniform(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi);
extern void effect_draw_textured_quad_shaded(s32 *rgba0, s32 *rgba1, s32 *rgba2, s32 *rgba3, s32 (*coords)[4], u64 prim,
                                 f32 *tex_uv, u32 tex0_hi);
// match: item_act_h_draw_text_fmt_b formats "\x02%s" using only its third argument (the string pointer)
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);

s32 sound_play_se_3d_at(s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
s32 sound_play_se_3d_loop_at(s32 se_id, s32 sound_id, s32 program, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);
void sound_draw_menu_vline(s32 pos_x, s32 pos_y, s32 height);
void sound_draw_clock_header(s32 pos_x, s32 pos_y);
void sound_draw_element_stats(s32 pos_x, s32 pos_y, s32 width, s32 show_preview);

#endif

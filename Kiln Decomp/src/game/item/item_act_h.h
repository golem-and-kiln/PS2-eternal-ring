/* Particle step helpers, font texture uploads, and formatted text wrappers. */
#ifndef ER_ITEM_ITEM_ACT_H_H
#define ER_ITEM_ITEM_ACT_H_H

#include "common.h"

typedef struct {
    f32 pos_x;                  /* 0x00 */
    f32 pos_y;                  /* 0x04 */
    f32 pos_z;                  /* 0x08 */
    f32 pos_w;                  /* 0x0C */
    s32 color[3];               /* 0x10 */
    s32 timer;                  /* 0x1C */
    s32 active;                 /* 0x20 */
    u8 pad_24[4];               /* 0x24 */
    s32 persist;                /* 0x28 */
    u8 pad_2C[0x24];            /* 0x2C */
    f32 target_x;               /* 0x50 */
    f32 target_y;               /* 0x54 */
    f32 target_z;               /* 0x58 */
    u8 pad_5C[0x34];            /* 0x5C */
} ItemActHParticle;             /* 0x90 */

extern s8 item_text_color_fmt[];
extern s8 str_fmt_color_tag_text[];
extern u8 *stage_asset_buf_a;
extern s32 item_hud_prev_hp;
extern s8 item_banner_prefix_fmt[];
extern s8 item_text_prefix_fmt[];
extern u8 *item_font_sjis_lut;
extern u8 *item_font_glyph_buf;
extern s32 item_hud_hp_trail_val;
extern s32 item_hud_hp_trail_timer;
extern s8 item_format_text_buf[];
extern u8 item_icon_atlas_buf[];

extern void CdArchive_WaitAll(void);
extern void FlushCache(s32 mode);
extern u8 *Texture_UploadTableMode1(s32 guard_flag, u8 *base, s32 upload);
extern void item_draw_font_text_blend(s32 pos_x, s32 pos_y, s8 *text);
extern void save_cd_read_entry(s32 guard_flag, u8 *base, s32 flags, s32 mode);

void item_act_h_step_particle_lerp(ItemActHParticle *particle);
void item_act_h_step_particle_fall(ItemActHParticle *particle);
void item_act_h_reset_font_state(void);
void item_act_h_init_font_data(u8 *font_buf);
void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags);
void item_act_h_upload_small_glyph(s32 glyph_idx, s32 load_clut);
void item_act_h_draw_text_fmt_a(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
void item_act_h_draw_text_fmt_c(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);
void item_act_h_draw_text_fmt_d(s32 pos_x, s32 pos_y, s32 val_a, s32 val_b);

#endif

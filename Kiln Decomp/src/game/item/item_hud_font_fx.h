/* Spell charge gauge update, particle batch renderer, icon texture upload, and HUD font renderer. */
#ifndef ER_ITEM_ITEM_HUD_FONT_FX_H
#define ER_ITEM_ITEM_HUD_FONT_FX_H

#include "common.h"
#include "eeregs.h"
#include <libvu0.h>

#define ITEM_HUD_SPR_WORK ((ItemHudSprWork *)EE_SPR_BASE)

typedef struct {
    u8 pad_00[0x14];        /* 0x000 */
    s16 spell_charge_gauge; /* 0x014 */
    s16 spell_cooldown;     /* 0x016 */
    u8 pad_18[0x68];        /* 0x018 */
    u16 spell_charge_timer; /* 0x080 */
    u8 pad_82[0x199];       /* 0x082 */
    u8 charge_paused;       /* 0x21B */
    u8 pad_21C[0x45];       /* 0x21C */
    u8 active_spell_slot;   /* 0x261 */
    u8 equipped_spells[10]; /* 0x262 */
    u8 pad_26C[0x0A];       /* 0x26C */
    s16 spell_seal_timer;   /* 0x276 */
    u8 pad_278[0x10];       /* 0x278 */
    u32 mode_flags;         /* 0x288 */
} ItemHudGameWork;

typedef struct {
    u8 pad_00[0x04];  /* 0x00 */
    s16 cooldown;     /* 0x04 */
    u8 pad_06[0xFA];  /* 0x06 */
} ItemHudSpellEntry;  /* 0x100 */

typedef struct {
    s32 screen_x;   /* 0x00 */
    s32 screen_y;   /* 0x04 */
    s32 screen_z;   /* 0x08 */
    s32 clip_flags; /* 0x0C */
} ItemHudProjVertex; /* 0x10 */

typedef struct {
    s32 color[3]; /* 0x00 */
    s32 timer;    /* 0x0C */
} ItemHudParticleColor;

typedef struct {
    f32 pos[4];                   /* 0x00 */
    ItemHudParticleColor color_q; /* 0x10 */
    s32 active;                   /* 0x20 */
    s32 type;                     /* 0x24 */
    s32 persist;                  /* 0x28 */
    u8 pad_2C[0x24];              /* 0x2C */
    f32 vel[3];                   /* 0x50 */
    u8 pad_5C[0x34];              /* 0x5C */
} ItemHudParticle;                /* 0x90 */

typedef struct {
    ItemHudParticleColor color_q; /* 0x00 */
    ItemHudProjVertex xyz;        /* 0x10 */
} ItemHudParticleVertex;          /* 0x20 */

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} ItemHudGifTag;

typedef struct {
    u8 pad_00[0x90];        /* 0x00 */
    ItemHudGifTag prim_tag; /* 0x90 */
    u8 pad_A0[0x40];        /* 0xA0 */
    u32 spr_pkt_addr;       /* 0xE0 */
} ItemHudSprWork;

extern ItemHudGameWork game_work_state;
extern u8 *spell_entry_table;
extern sceVu0FMATRIX world_view_matrix;
extern ItemHudProjVertex model_proj_vert_buf[];
extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern ItemHudParticle *item_particle_pool;
extern u8 *item_font_sjis_lut;
extern u8 *item_font_glyph_buf;
extern s32 item_font_text_rgba[4];
extern u8 item_icon_atlas_buf[];
extern u8 item_icon_clut_buf[];

extern void FlushCache(s32 mode);
extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void Texture_SendTexFlush(void);
extern void Vu0_LoadMatrix(void *matrix);
extern void gfx_set_gs_alpha(s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 mode_e, s32 mode_f);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
extern void item_act_h_upload_glyph_tex(void *glyph_data, void *clut_data, s32 flags);
extern void item_act_h_upload_small_glyph(s32 glyph_idx, s32 load_clut);

void item_update_spell_charge_gauge(void);
void item_step_particle_drift(ItemHudParticle *particle);
void item_render_particles(void);
void item_upload_icon_tex(s32 icon_id);
void item_draw_font_text_blend(s32 pos_x, s32 pos_y, const char *text);
void item_draw_font_text_add(s32 pos_x, s32 pos_y, const char *text);

#endif

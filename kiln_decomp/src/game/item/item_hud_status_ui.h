/* In-game HUD status bars, proximity compass, sprite quad emitter, and bar panel UI. */
#ifndef ER_ITEM_ITEM_HUD_STATUS_UI_H
#define ER_ITEM_ITEM_HUD_STATUS_UI_H

#include "common.h"
#include "eeregs.h"

#define ITEM_HUD_STATUS_SPR_WORK ((ItemHudStatusSprWork *)EE_SPR_BASE)

typedef struct {
    u32 word0; /* 0x00 */
    u32 word1; /* 0x04 */
    u32 word2; /* 0x08 */
    u32 word3; /* 0x0C */
} ItemHudStatusGifTag;

typedef struct {
    u64 data; /* 0x00 */
    u64 reg;  /* 0x08 */
} ItemHudStatusGifAdPair;

typedef struct {
    f32 stq[3];  /* 0x00 */
    u32 pad_0C;  /* 0x0C */
    s32 rgba[4]; /* 0x10 */
    s32 xyz[4];  /* 0x20 */
} ItemHudStatusSpriteVertex;

typedef struct {
    u8 pad_00[0x90];               /* 0x00 */
    ItemHudStatusGifTag prim_tag;  /* 0x90 */
    ItemHudStatusGifTag tex_tag_a; /* 0xA0 */
    ItemHudStatusGifTag tex_tag_b; /* 0xB0 */
    u8 pad_C0[0x24];               /* 0xC0 */
    u32 pkt_cursor;                /* 0xE4 */
} ItemHudStatusSprWork;

typedef struct {
    u8 pad_00[0x04];        /* 0x000 */
    s16 cur_hp;             /* 0x004 */
    s16 max_hp;             /* 0x006 */
    s16 cur_mp;             /* 0x008 */
    s16 max_mp;             /* 0x00A */
    u8 pad_0C[0x08];        /* 0x00C */
    s16 spell_charge_gauge; /* 0x014 */
    u8 pad_16[0x5F];        /* 0x016 */
    s8 hud_opacity;         /* 0x075 */
    u8 pad_76[0x12];        /* 0x076 */
    s64 hud_frame_ticks;    /* 0x088 */
    u8 pad_90[0x18A];       /* 0x090 */
    s8 cam_anchor_flag_a;   /* 0x21A */
    u8 pad_21B[0x52];       /* 0x21B */
    s8 stream_load_state;   /* 0x26D */
    u8 pad_26E[0x1A];       /* 0x26E */
    u32 mode_flags;         /* 0x288 */
} ItemHudStatusGameWork;

typedef struct {
    f32 pos[4]; /* 0x00 */
    f32 rot[4]; /* 0x10 */
} ItemHudStatusCamera;

typedef struct {
    u32 pad_00;       /* 0x00 */
    u16 active_slots; /* 0x04 */
} ItemHudStatusStageCtrl;

typedef struct {
    u16 pad_00;      /* 0x00 */
    u16 flags;       /* 0x02 */
    u8 pad_04[0x8C]; /* 0x04 */
    f32 pos[4];      /* 0x90 */
} ItemHudStatusActor;

typedef struct {
    ItemHudStatusActor *actor; /* 0x000 */
    u16 slot_id;               /* 0x004 */
    u8 pad_06[0x17A];          /* 0x006 */
} ItemHudStatusActorSlot;      /* 0x180 */

extern s32 display_context_state;
extern u32 spr_dma_buffers[2];
extern s32 item_hud_hp_flash_timer;
extern s32 item_hud_prev_hp;
extern const char item_hud_fmt_value[];
extern const char item_hud_seal_label[];
extern s32 item_hud_hp_trail_val;
extern s32 item_hud_hp_trail_timer;
extern ItemHudStatusGameWork game_work_state;
extern ItemHudStatusCamera game_camera;
extern u32 game_frame_counter;
extern ItemHudStatusStageCtrl *stage_control;
extern ItemHudStatusActorSlot active_actor_slots[0x40];

extern void FlushCache(s32 mode);
extern void GifDma_SendSprChain(u32 addr, u32 qwc);
extern void Vector_Subtract(void *dst, void *lhs, void *rhs);
extern void gfx_set_gs_alpha(s32 mode_a, s32 mode_b, s32 mode_c, s32 mode_d, s32 mode_e, s32 mode_f);
extern void item_update_spell_charge_gauge(void);
extern void item_act_f_set_digit_uv(f32 *tex_uv, u8 digit_char);
extern void item_act_h_draw_text_fmt_b(s32 pos_x, s32 pos_y, const char *text);
extern void item_hud_draw_quick_item_bar(void);
extern void effect_draw_textured_quad_uniform(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi);
extern void item_hud_draw_area_banner(void);
extern void player_add_hp(s32 amount);
extern void player_add_mp(s32 amount);

void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);
void item_hud_draw_bar_panel(s32 pos_x, s32 pos_y, s32 height_flags);
void item_hud_update_and_draw(void);
void item_hud_step_debug_hp(s32 slow_step);

#endif

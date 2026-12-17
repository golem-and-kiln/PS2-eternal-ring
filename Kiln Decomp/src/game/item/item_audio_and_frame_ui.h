/* BGM reset, 2D/3D SE voice slot management, ring category lookups, and menu frame/gauge drawing. */
#ifndef ER_ITEM_ITEM_AUDIO_AND_FRAME_UI_H
#define ER_ITEM_ITEM_AUDIO_AND_FRAME_UI_H

#include "common.h"
#include "sound/sound.h"

typedef struct {
    s32 slot_active[4]; /* 0x00 */
    s32 voice_ids[4];   /* 0x10 */
    s32 seq_ids[4];     /* 0x20 */
    u16 extra_voice_a;  /* 0x30 */
    u16 pad_32;         /* 0x32 */
    u16 extra_voice_b;  /* 0x34 */
    u16 pad_36;         /* 0x36 */
    s32 reverb_slot;    /* 0x38 */
    u8 pad_3C[0x24];    /* 0x3C */
    s32 current_slot;   /* 0x60 */
    s32 fade_step;      /* 0x64 */
    s32 volume;         /* 0x68 */
    s32 bgm_counter;    /* 0x6C */
    s32 mode;           /* 0x70 */
} ItemAudioBgmDriver;

typedef struct {
    u8 pad_00[0x167];      /* 0x000 */
    s8 bgm_reset_flag;     /* 0x167 */
} ItemAudioGameWork;

typedef struct {
    s8 active;             /* 0x00 */
    s8 state;              /* 0x01 */
    s8 reserved_02;        /* 0x02 */
    s8 flags;              /* 0x03 */
    f32 *pos;              /* 0x04 */
    f32 range;             /* 0x08 */
    s16 base_volume;       /* 0x0C */
    s16 volume;            /* 0x0E */
    f32 local_pos[3];      /* 0x10 */
    u8 pad_1C[0x04];       /* 0x1C */
    s16 env_params[4];     /* 0x20 */
    s32 timer;             /* 0x28 */
    s32 se_id;             /* 0x2C */
    s16 playing;           /* 0x30 */
    s16 voice_id;          /* 0x32 */
    s16 channel;           /* 0x34 */
    s16 note_key;          /* 0x36 */
    u16 note;              /* 0x38 */
    s16 pan;               /* 0x3A */
    s16 bend;              /* 0x3C */
    u8 pad_3E[0x42];       /* 0x3E */
} ItemAudioSeSlot;

typedef struct {
    s32 volume;            /* 0x00 */
    s32 pan;               /* 0x04 */
    s32 bend;              /* 0x08 */
} ItemAudioSeSpatial;

typedef struct {
    u8 pad_00000[0x76280]; /* 0x00000 */
    s16 se_remap_table[1]; /* 0x76280 */
} ItemAudioStageCtrl;

extern ItemAudioBgmDriver *bgm_driver_state;
extern ItemAudioBgmDriver *bgm_driver_state_alt;
extern ItemAudioGameWork game_work_state;
extern ItemAudioSeSlot se_voice_slots[64];
extern ItemAudioSeSlot *se_voice_scratch_ptr;
extern ItemAudioStageCtrl *stage_control;
extern f32 game_camera[];

extern s32 Sound_ScaleSeVolume(s32 volume);
extern s32 item_calc_se_spatial_params(f32 *listener_pos, f32 *source_pos, f32 max_range, s32 base_volume,
                                       ItemAudioSeSpatial *out_spatial);
extern void gfx_set_gs_alpha(s32 blend_a, s32 blend_b, s32 blend_c, s32 blend_d, s32 blend_e, s32 blend_f);
extern void ring_upload_menu_texture(s32 tex_id, s32 vram_addr, s32 clut_addr);
extern void item_gfx_draw_sprite_quad(s32 *rgba, s32 (*coords)[4], u64 prim, f32 *tex_uv, u32 tex0_hi, s32 count);

void item_reset_bgm_driver(void);
void item_update_se_voices(void);
s32 item_play_se_voice(void);
s32 item_get_ring_category(s32 ring_id);
s32 item_get_special_ring_index(s32 ring_id);
void item_draw_menu_screen_frame(void);
void item_draw_ring_level_gauge(s32 level, s32 pos_x, s32 pos_y, s32 alpha);

#endif

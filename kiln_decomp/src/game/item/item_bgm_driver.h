/* BGM driver sequence playback, stage voice loading, and fade control for item audio subsystem. */
#ifndef ER_ITEM_ITEM_BGM_DRIVER_H
#define ER_ITEM_ITEM_BGM_DRIVER_H

#include "common.h"

typedef struct {
    u8 bytes[4]; /* 0x00 */
} ItemBgmVoiceTag;

typedef struct {
    u8 pad_00[0x124];    /* 0x000 */
    u8 bgm_mode;         /* 0x124 */
    u8 bgm_stage_id;     /* 0x125 */
    u8 pad_126[0x02];    /* 0x126 */
    s32 audio_offsets[8]; /* 0x128 */
    s32 audio_sizes[8];   /* 0x148 */
} ItemBgmStageControl;

typedef struct {
    ItemBgmStageControl *stage_ctrl; /* 0x00 */
} ItemBgmMemoryArena;

typedef struct {
    u8 pad_00[0x164];     /* 0x000 */
    s8 extra_voice_error; /* 0x164 */
    u8 pad_165;           /* 0x165 */
    s8 sound_freed_flag;  /* 0x166 */
} ItemBgmGameWork;

typedef struct {
    s32 slot_active[4]; /* 0x00 */
    s32 voice_ids[4];   /* 0x10 */
    s32 seq_ids[4];     /* 0x20 */
    s32 extra_voice_a;  /* 0x30 */
    s32 extra_voice_b;  /* 0x34 */
    s32 reverb_slot;    /* 0x38 */
    u8 pad_3C[0x24];    /* 0x3C */
    s32 current_slot;   /* 0x60 */
    s32 fade_step;      /* 0x64 */
    s32 volume;         /* 0x68 */
    s32 bgm_counter;    /* 0x6C */
    s32 mode;           /* 0x70 */
} ItemBgmDriverState;

extern u8 game_clock_hour;
extern u8 bgm_volume_setting;
extern s8 bgm_voice_load_error;
extern ItemBgmGameWork game_work_state;
extern ItemBgmDriverState bgm_driver_state_buf;
extern ItemBgmMemoryArena *memory_arena;
extern ItemBgmVoiceTag bgm_default_voice_tag[];
extern s32 voice_adx_searched;
extern ItemBgmDriverState *bgm_driver_state;

extern void Sound_StopStream(void);
extern void Sound_InitSePointers(void);
extern void Sound_ClearSeVoiceSlots(void);
extern void Sound_StopAllSeVoices(void);

void item_load_extra_voice(void);
void item_load_bgm_bank(void);
void item_unload_all_audio(void);
void item_update_bgm_sequence(void);
void item_advance_bgm_slot(s32 step);
void item_init_sound_driver_no_reverb(void);
void item_apply_bgm_fade_volume(void);
void item_start_bgm_playback(void);

#endif

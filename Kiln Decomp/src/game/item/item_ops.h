#ifndef ER_ITEM_ITEM_OPS_H
#define ER_ITEM_ITEM_OPS_H

#include "common.h"
#include "core/display.h"
#include "core/game.h"
#include "sound/sound.h"

typedef struct {
    s32 slot_active[4]; /* 0x00 */
    s32 voice_ids[4];   /* 0x10 */
    s32 seq_ids[4];     /* 0x20 */
    union {
        struct {
            s32 voice_a; /* 0x30 */
            s32 voice_b; /* 0x34 */
        } words;
        struct {
            u16 default_pitch; /* 0x30 */
            u16 pad_32;        /* 0x32 */
            u16 alt_pitch;     /* 0x34 */
            u16 pad_36;        /* 0x36 */
        } halves;
    } extra;            /* 0x30 */
    s32 reverb_slot;    /* 0x38 */
    u8 pad_3C[0x24];    /* 0x3C */
    s32 current_slot;   /* 0x60 */
    s32 fade_step;      /* 0x64 */
    s32 volume;         /* 0x68 */
    s32 bgm_counter;    /* 0x6C */
    s32 mode;           /* 0x70 */
    u8 pad_74[0x0C];    /* 0x74 */
} BgmDriverState;

typedef struct {
    u32 pad_00;         /* 0x00 */
    s32 mode;           /* 0x04 */
    s32 header_offset;  /* 0x08 */
    s32 sample_offset;  /* 0x0C */
    s32 seq_offsets[4]; /* 0x10 */
    u8 pad_20[0x08];    /* 0x20 */
    s32 header_size;    /* 0x28 */
    s32 sample_size;    /* 0x2C */
    s32 seq_sizes[4];   /* 0x30 */
} BgmPackHeader;

typedef struct {
    s8 active;         /* 0x00 */
    s8 state;          /* 0x01 */
    s8 pad_02;         /* 0x02 */
    s8 flags;          /* 0x03 */
    f32 *pos;          /* 0x04 */
    f32 range;         /* 0x08 */
    s16 sound_id;      /* 0x0C */
    s16 volume;        /* 0x0E */
    f32 local_pos[3];  /* 0x10 */
    u8 pad_1C[0x04];   /* 0x1C */
    s16 pad_20;        /* 0x20 */
    s16 pad_22;        /* 0x22 */
    s16 pad_24;        /* 0x24 */
    s16 pad_26;        /* 0x26 */
    s32 timer;         /* 0x28 */
    s32 se_id;         /* 0x2C */
    s16 playing;       /* 0x30 */
    s16 pitch;         /* 0x32 */
    s16 channel;       /* 0x34 */
    s16 note_key;      /* 0x36 */
    s16 program;       /* 0x38 */
    s16 pan;           /* 0x3A */
    s16 bend;          /* 0x3C */
    u8 pad_3E[0x42];   /* 0x3E */
} SeVoiceSlot;

typedef struct {
    u8 pad_00[0x04];   /* 0x00 */
    u16 pan;           /* 0x04 */
    u16 pad_06;        /* 0x06 */
    u16 bend;          /* 0x08 */
} SeSpatialResult;

extern f32 game_camera[];
extern s32 voice_adx_sector_table[][128];
extern s32 voice_adx_file_info[];
extern BgmDriverState bgm_driver_state_buf;
extern SeVoiceSlot se_voice_slots[64];
extern SeVoiceSlot se_voice_scratch_slot;
extern s32 sound_stream_active;
extern s32 voice_adx_searched;
extern BgmDriverState *bgm_driver_state;
extern BgmPackHeader *bgm_pack_header;
extern s32 bgm_load_step;
extern s32 bgm_pending_id;
extern s32 bgm_transfer_substep;
extern s32 bgm_voice_upload_substep;
extern BgmDriverState *bgm_driver_state_alt;
extern SeVoiceSlot *se_voice_scratch_ptr;
extern u8 sound_bgm_poll_reply_buf[];

extern s32 item_w29_c_load_se_voice_bank(void);
extern s32 item_calc_se_spatial_params(f32 *listener, f32 *source, f32 range, SeSpatialResult *out_spatial);
extern void save_card_b_cd_seek_last(s32 offset);

void Sound_FreeExtraVoiceAndReset(void);
void Sound_FadeOutAndStopAll(void);
void item_update_bgm_sequence(void);
void Sound_InitAudioSystem(void);
void Sound_StepAndPollBgm(void);
void item_apply_bgm_fade_volume(void);
void Sound_BeginBgmFadeOut(void);
void Sound_QueueBgmPack(s32 bgm_id, BgmPackHeader *pack_header);
void Sound_ResetSpuAndReinit(void);
void Sound_PlayStreamedChunk(s32 table_row);
void Sound_StartStreamSlot(s32 table_row, s32 table_col);
void Sound_ResumeStream(void);
void Sound_StopStream(void);
void Sound_InitSePointers(void);
void Sound_ClearSeVoiceSlots(void);
void item_update_se_voices(void);
void Sound_ForceFadeAllSeVoices(void);
void Sound_StopAllSeVoices(void);
s32 Sound_ScaleSeVolume(s32 volume);
void Sound_StopOrFadeSeSlot(s32 slot_index, s32 fade);

#endif

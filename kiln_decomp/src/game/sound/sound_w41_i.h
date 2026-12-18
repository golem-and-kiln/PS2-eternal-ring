#ifndef ER_SOUND_SOUND_W41_I_H
#define ER_SOUND_SOUND_W41_I_H

#include "common.h"
#include "sound/sound.h"

typedef struct {
    u8 bytes[4]; /* 0x00 */
} SoundW41IBgmTag;

typedef struct {
    s32 slot_active[4]; /* 0x00 */
    s32 voice_ids[4];   /* 0x10 */
    s32 seq_ids[4];     /* 0x20 */
    u8 pad_30[0x30];    /* 0x30 */
    s32 current_slot;   /* 0x60 */
    s32 fade_step;      /* 0x64 */
    s32 volume;         /* 0x68 */
    s32 bgm_counter;    /* 0x6C */
    s32 mode;           /* 0x70 */
} SoundW41IBgmState;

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
} SoundW41IBgmPack;

extern SoundW41IBgmTag bgm_default_voice_tag[];
extern s32 bgm_iop_header_addr;
extern s32 bgm_iop_sample_addr;
extern SoundW41IBgmState *bgm_driver_state;
extern SoundW41IBgmPack *bgm_pack_header;
extern s32 bgm_load_step;
extern s32 bgm_transfer_substep;
extern s32 bgm_voice_upload_substep;

extern void FlushCache(s32 mode);

s32 sound_w41_i_step_load_bgm_pack(void);

#endif

#ifndef ER_SOUND_SOUND_OPS_A_H
#define ER_SOUND_SOUND_OPS_A_H

#include "common.h"
#include "sound/sound.h"

typedef struct {
    s8 active;        /* 0x00 */
    s8 state;         /* 0x01 */
    s8 pad_02;        /* 0x02 */
    s8 flags;         /* 0x03 */
    f32 *pos;         /* 0x04 */
    f32 range;        /* 0x08 */
    s16 sound_id;     /* 0x0C */
    s16 volume;       /* 0x0E */
    f32 local_pos[3]; /* 0x10 */
    u8 pad_1C[0x04];  /* 0x1C */
    s16 pad_20;       /* 0x20 */
    s16 pad_22;       /* 0x22 */
    s16 pad_24;       /* 0x24 */
    s16 pad_26;       /* 0x26 */
    s32 timer;        /* 0x28 */
    s32 se_id;        /* 0x2C */
    s16 playing;      /* 0x30 */
    s16 pitch;        /* 0x32 */
    s16 channel;      /* 0x34 */
    s16 note_key;     /* 0x36 */
    s16 program;      /* 0x38 */
    s16 pan;          /* 0x3A */
    s16 bend;         /* 0x3C */
    u8 pad_3E[0x42];  /* 0x3E */
} SoundOpsASeVoiceSlot;

extern u8 sound_se_slot_overflow[];
extern SoundOpsASeVoiceSlot se_voice_slots[64];
extern SoundOpsASeVoiceSlot *se_voice_scratch_ptr;

extern s32 item_play_se_voice(void);

s32 sound_ops_a_remote_stream_cmd(void);
s32 sound_ops_a_play_se_simple(s32 se_id, s32 packed_param);
s32 sound_ops_a_play_se_loop(s32 se_id, s32 packed_param);
s32 sound_ops_a_play_se_3d(s32 se_id, s32 packed_param, f32 *pos, f32 range);
s32 sound_ops_a_play_se_3d_loop(s32 se_id, s32 packed_param, f32 *pos, f32 range);
void sound_ops_a_set_se_pos(s32 slot_index, f32 pos_x, f32 pos_y, f32 pos_z, f32 range);

#endif

/* BGM voice/sequence bank loading, time-of-day sequence switching, and volume fade control. */
#include "common.h"
#include "item/item_bgm_driver.h"
#include "sound/sound.h"
#include <eekernel.h>
#include <libgraph.h>

void item_load_extra_voice(void) {
    ItemBgmStageControl *stage_ctrl;

    stage_ctrl = memory_arena->stage_ctrl;
    bgm_driver_state->extra_voice_b = SoundDriver_LoadVoice(
        5,
        stage_ctrl->audio_offsets[0],
        stage_ctrl->audio_sizes[0],
        stage_ctrl->audio_offsets[1],
        stage_ctrl->audio_sizes[1],
        0
    );
    while (SoundDriver_StepUpload() == 0) {
    }
    if (bgm_driver_state->extra_voice_b < 0) {
        game_work_state.extra_voice_error = 1;
    }
    SoundDriver_ResendVoiceSamples(bgm_driver_state->extra_voice_b, 0);
    while (SoundDriver_StepUpload() == 0) {
    }
    while (SoundDriver_IsTransferDone(0) == 0) {
    }
    SoundDriver_FreeSampleBuffer(bgm_driver_state->extra_voice_b);
    FlushCache(0);
    sceGsSyncV(0);
}

void item_load_bgm_bank(void) {
    ItemBgmVoiceTag unused_tag = bgm_default_voice_tag[0];
    ItemBgmStageControl *stage_ctrl;
    u8 stage_id;
    s32 i;

    (void)unused_tag;
    stage_ctrl = memory_arena->stage_ctrl;
    stage_id = stage_ctrl->bgm_stage_id;
    bgm_driver_state->voice_ids[0] = SoundDriver_LoadVoice(
        0,
        stage_ctrl->audio_offsets[2],
        stage_ctrl->audio_sizes[2],
        stage_ctrl->audio_offsets[3],
        stage_ctrl->audio_sizes[3],
        0
    );
    if (bgm_driver_state->voice_ids[0] < 0) {
        bgm_voice_load_error = 1;
    }
    SoundDriver_ResendVoiceSamples(bgm_driver_state->voice_ids[0], 0);
    while (SoundDriver_StepUpload() == 0) {
    }
    while (SoundDriver_IsTransferDone(0) == 0) {
    }
    SoundDriver_FreeSampleBuffer(bgm_driver_state->voice_ids[0]);
    bgm_driver_state->mode = memory_arena->stage_ctrl->bgm_mode;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->seq_ids[i] = -1;
    }
    if (bgm_driver_state->mode == 1) {
        for (i = 0; i < 4; i++) {
            stage_ctrl = memory_arena->stage_ctrl;
            bgm_driver_state->seq_ids[i] = SoundDriver_LoadSequence(
                i,
                bgm_driver_state->voice_ids[0],
                stage_ctrl->audio_offsets[i + 4],
                stage_ctrl->audio_sizes[i + 4]
            );
            while (SoundDriver_StepUpload() == 0) {
            }
        }
    } else {
        stage_ctrl = memory_arena->stage_ctrl;
        bgm_driver_state->seq_ids[0] = SoundDriver_LoadSequence(
            0,
            bgm_driver_state->voice_ids[0],
            stage_ctrl->audio_offsets[4],
            stage_ctrl->audio_sizes[4]
        );
        while (SoundDriver_StepUpload() == 0) {
        }
    }
    if (stage_id == 0x0D || stage_id == 0x11 || stage_id == 0x18 || stage_id == 0x1A) {
        bgm_driver_state->mode = 2;
    }
    bgm_driver_state->current_slot = -1;
    FlushCache(0);
    sceGsSyncV(0);
}

void item_unload_all_audio(void) {
    s32 freed_count;
    s32 i;

    freed_count = 0;
    SoundDriver_StopSequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]);
    Sound_StopAllSeVoices();
    SoundDriver_FlushCommands();
    SoundDriver_Remote(1, 0x1030, 0);
    SoundDriver_Remote(1, 0x1030, 4);
    SoundDriver_Remote(1, 0x1030, 5);
    SoundDriver_FlushCommands();
    for (i = 3; i >= 0; i--) {
        if (bgm_driver_state->seq_ids[i] != -1) {
            freed_count += SoundDriver_FreeSequence(bgm_driver_state->seq_ids[i]);
        }
    }
    freed_count += SoundDriver_FreeVoice(bgm_driver_state->voice_ids[0]);
    freed_count += SoundDriver_FreeVoice(bgm_driver_state->extra_voice_b);
    Sound_ClearSeVoiceSlots();
    bgm_driver_state->current_slot = -1;
    bgm_driver_state->volume = 0;
    for (i = 3; i >= 0; i--) {
        bgm_driver_state->voice_ids[i] = 0;
        bgm_driver_state->seq_ids[i] = -1;
        bgm_driver_state->slot_active[i] = 0;
    }
    bgm_driver_state->bgm_counter = 0;
    bgm_driver_state->fade_step = 0;
    if (freed_count != 0) {
        game_work_state.sound_freed_flag = 1;
    }
    FlushCache(0);
    sceGsSyncV(0);
    Sound_StopStream();
    sceGsSyncV(0);
}

void item_update_bgm_sequence(void) {
    s32 next_slot;

    if (bgm_driver_state->current_slot == -1) {
        return;
    }
    if (bgm_driver_state->fade_step > 0) {
        bgm_driver_state->fade_step++;
        item_apply_bgm_fade_volume();
    }
    if (SoundDriver_IsSequencePlaying(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]) != 0) {
        return;
    }
    switch (bgm_driver_state->mode) {
    case 1:
        next_slot = bgm_driver_state->current_slot;
        switch (next_slot) {
        case 0:
            if (game_clock_hour >= 18) {
                next_slot = 1;
            }
            break;
        case 1:
            next_slot = 2;
            break;
        case 2:
            if (game_clock_hour >= 6 && game_clock_hour <= 18) {
                next_slot = 3;
            }
            break;
        case 3:
            next_slot = 0;
            break;
        }
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot = next_slot;
        bgm_driver_state->slot_active[next_slot] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        item_apply_bgm_fade_volume();
        break;
    case 2:
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot++;
        if (bgm_driver_state->current_slot == 2) {
            bgm_driver_state->current_slot = 1;
        }
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        item_apply_bgm_fade_volume();
        break;
    case 0:
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        item_apply_bgm_fade_volume();
        break;
    }
}

void item_advance_bgm_slot(s32 step) {
    if (SoundDriver_IsSequencePlaying(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]) == 0) {
        return;
    }
    SoundDriver_StopSequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot]);
    switch (bgm_driver_state->mode) {
    case 1:
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot += step;
        if (bgm_driver_state->current_slot == 4) {
            bgm_driver_state->current_slot = 0;
        }
        if (bgm_driver_state->current_slot < 0) {
            bgm_driver_state->current_slot = 3;
        }
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        bgm_driver_state->fade_step = 0;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        break;
    case 2:
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 0;
        bgm_driver_state->current_slot = (bgm_driver_state->current_slot == 0) ? 1 : 0;
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        bgm_driver_state->fade_step = 0;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        break;
    case 0:
        bgm_driver_state->slot_active[bgm_driver_state->current_slot] = 1;
        bgm_driver_state->fade_step = 0;
        SoundDriver_PlaySequence(bgm_driver_state->seq_ids[bgm_driver_state->current_slot], 1);
        break;
    }
}

void item_init_sound_driver_no_reverb(void) {
    SoundDriver_Init();
    SoundDriver_Remote(1, 0x100, 0xA, 0x800);
    Sound_InitSePointers();
    Sound_ClearSeVoiceSlots();
    bgm_driver_state_buf.current_slot = -1;
    bgm_driver_state = &bgm_driver_state_buf;
    SoundDriver_EnableOutput();
    voice_adx_searched = 0;
}

void item_apply_bgm_fade_volume(void) {
    s32 base_volume;

    if (bgm_driver_state->current_slot == -1) {
        return;
    }
    base_volume = ((s32)bgm_volume_setting * 4) - 1;
    bgm_driver_state->volume = base_volume;
    if (bgm_driver_state->fade_step != 0) {
        bgm_driver_state->volume = base_volume - (bgm_driver_state->fade_step * 4);
    }
    if (bgm_driver_state->volume <= 0) {
        bgm_driver_state->volume = 1;
    }
    SoundDriver_SetSequenceVolume(
        bgm_driver_state->seq_ids[bgm_driver_state->current_slot],
        (s16)bgm_driver_state->volume
    );
}

void item_start_bgm_playback(void) {
    s32 initial_slot;

    if (bgm_driver_state->mode != 1) {
        initial_slot = 0;
    } else if (game_clock_hour >= 6 && game_clock_hour <= 17) {
        initial_slot = 0;
    } else {
        initial_slot = 2;
    }
    bgm_driver_state->slot_active[initial_slot] = 1;
    bgm_driver_state->current_slot = initial_slot;
    bgm_driver_state->fade_step = 0;
    item_apply_bgm_fade_volume();
    SoundDriver_PlaySequence(bgm_driver_state->seq_ids[initial_slot], 1);
    item_apply_bgm_fade_volume();
}

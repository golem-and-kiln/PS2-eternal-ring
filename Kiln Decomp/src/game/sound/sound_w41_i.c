#include <stdint.h>
#include "common.h"
#include "sound/sound_w41_i.h"
#include <sifrpc.h>

s32 sound_w41_i_step_load_bgm_pack(void) {
    SoundW41IBgmPack *pack;
    s32 result;
    s32 i;

    result = 0;
    pack = bgm_pack_header;
    switch (bgm_load_step) {
    case 1:
        switch (bgm_voice_upload_substep) {
        case 0:
            bgm_iop_header_addr = sceSifAllocIopHeap(pack->header_size);
            if (bgm_iop_header_addr == 0) {
                return 0;
            }
            SoundDriver_StartUpload(bgm_iop_header_addr, (s32)(uintptr_t)((u8 *)pack + pack->header_offset), pack->header_size);
            bgm_voice_upload_substep++;
            break;
        case 1:
            if (SoundDriver_StepUpload() != 0) {
                bgm_iop_sample_addr = sceSifAllocIopHeap(pack->sample_size);
                if (bgm_iop_sample_addr == 0) {
                    return 0;
                }
                SoundDriver_StartUpload(bgm_iop_sample_addr, (s32)(uintptr_t)((u8 *)pack + pack->sample_offset), pack->sample_size);
                bgm_voice_upload_substep++;
            }
            break;
        case 2:
            if (SoundDriver_StepUpload() != 0) {
                bgm_driver_state->voice_ids[0] = SoundDriver_BindIopVoice(
                    0, bgm_iop_header_addr, pack->header_size, bgm_iop_sample_addr, pack->sample_size, 0);
                SoundDriver_ResendVoiceSamples(bgm_driver_state->voice_ids[0], 0);
                bgm_voice_upload_substep++;
                bgm_load_step++;
            }
            break;
        }
        break;
    case 2:
        if (bgm_transfer_substep == 0) {
            if (SoundDriver_StepUpload() != 0) {
                bgm_transfer_substep++;
            }
        } else if (bgm_transfer_substep == 1) {
            if (SoundDriver_IsTransferDone(0) != 0) {
                bgm_transfer_substep = 0;
                bgm_load_step++;
            }
        }
        break;
    case 3:
        SoundDriver_FreeSampleBuffer(bgm_driver_state->voice_ids[0]);
        bgm_driver_state->mode = pack->mode;
        for (i = 3; i >= 0; i--) {
            bgm_driver_state->seq_ids[i] = -1;
        }
        bgm_load_step++;
        break;
    case 4:
        switch (bgm_transfer_substep) {
        case 0:
            bgm_driver_state->seq_ids[0] = SoundDriver_LoadSequence(
                0, bgm_driver_state->voice_ids[0], (s32)(uintptr_t)((u8 *)pack + pack->seq_offsets[0]), pack->seq_sizes[0]);
            bgm_transfer_substep++;
            break;
        case 1:
            if (SoundDriver_StepUpload() != 0) {
                bgm_transfer_substep++;
            }
            break;
        case 2:
            if (SoundDriver_IsTransferDone(0) != 0) {
                if (bgm_driver_state->mode == 0) {
                    bgm_load_step = 8;
                } else {
                    bgm_transfer_substep = 0;
                    bgm_load_step++;
                }
            }
            break;
        }
        break;
    case 5:
        switch (bgm_transfer_substep) {
        case 0:
            bgm_driver_state->seq_ids[1] = SoundDriver_LoadSequence(
                1, bgm_driver_state->voice_ids[0], (s32)(uintptr_t)((u8 *)pack + pack->seq_offsets[1]), pack->seq_sizes[1]);
            bgm_transfer_substep++;
            break;
        case 1:
            if (SoundDriver_StepUpload() != 0) {
                bgm_transfer_substep++;
            }
            break;
        case 2:
            if (SoundDriver_IsTransferDone(0) != 0) {
                bgm_transfer_substep = 0;
                bgm_load_step++;
            }
            break;
        }
        break;
    case 6:
        switch (bgm_transfer_substep) {
        case 0:
            bgm_driver_state->seq_ids[2] = SoundDriver_LoadSequence(
                2, bgm_driver_state->voice_ids[0], (s32)(uintptr_t)((u8 *)pack + pack->seq_offsets[2]), pack->seq_sizes[2]);
            bgm_transfer_substep++;
            break;
        case 1:
            if (SoundDriver_StepUpload() != 0) {
                bgm_transfer_substep++;
            }
            break;
        case 2:
            if (SoundDriver_IsTransferDone(0) != 0) {
                bgm_transfer_substep = 0;
                bgm_load_step++;
            }
            break;
        }
        break;
    case 7:
        switch (bgm_transfer_substep) {
        case 0:
            bgm_driver_state->seq_ids[3] = SoundDriver_LoadSequence(
                3, bgm_driver_state->voice_ids[0], (s32)(uintptr_t)((u8 *)pack + pack->seq_offsets[3]), pack->seq_sizes[3]);
            bgm_transfer_substep++;
            break;
        case 1:
            if (SoundDriver_StepUpload() != 0) {
                bgm_transfer_substep++;
            }
            break;
        case 2:
            if (SoundDriver_IsTransferDone(0) != 0) {
                bgm_transfer_substep = 0;
                bgm_load_step++;
            }
            break;
        }
        break;
    case 8:
        bgm_driver_state->current_slot = -1;
        result = bgm_driver_state->mode + 1;
        break;
    }
    FlushCache(0);
    return result;
}

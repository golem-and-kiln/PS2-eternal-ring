/* SPU2 IOP audio ring buffer and PCM DMA streaming (audioDec*). */
#include "gfx/movie.h"
#include <eekernel.h>
#include <libsdr.h>
#include <sifrpc.h>

int MovieAudio_Init(MovieAudio *audio, u8 *data, int size, int iop_buffer_size) {
    int iop_block;

    audio->state = MOVIE_AUDIO_STATE_INIT;
    audio->header_count = 0;
    audio->put = 0;
    audio->count = 0;
    audio->total_bytes = 0;
    audio->total_bytes_sent = 0;
    audio->iop_last_pos = 0;
    audio->data = data;
    audio->size = size;
    audio->iop_buffer_size = iop_buffer_size;
    iop_block = sceSifAllocIopHeap(iop_buffer_size);
    audio->iop_buffer = iop_block;
    if (iop_block < 0) {
        scePrintf("Cannot allocate IOP memory\n");
        return 0;
    }
    scePrintf("Allocate IOP memory 0x%08x\n", iop_block);
    return 1;
}

void MovieAudio_Reset(MovieAudio *audio) {
    sceSdRemote(1, 0x8010, 0x980, 0);
    sceSdRemote(1, 0x8010, 0xA80, 0);
    sceSdRemote(1, 0x8010, 0x981, 0);
    sceSdRemote(1, 0x8010, 0xA81, 0);
    sceSdRemote(1, 0x80E0, 0, 2, 0, 0);
    sceSdRemote(1, 0x80E0, 1, 2, 0, 0);
    audio->state = MOVIE_AUDIO_STATE_INIT;
    audio->header_count = 0;
    audio->put = 0;
    audio->count = 0;
    audio->total_bytes = 0;
    audio->total_bytes_sent = 0;
    audio->iop_last_pos = 0;
}

int MovieAudio_Delete(MovieAudio *audio) {
    sceSifFreeIopHeap(audio->iop_buffer);
    return 1;
}

void MovieAudio_BeginPut(MovieAudio *audio, u8 **first, int *first_size, u8 **second, int *second_size) {
    int free_size;

    if (audio->state == MOVIE_AUDIO_STATE_INIT) {
        *first = audio->header + audio->header_count;
        *first_size = sizeof(audio->header) - audio->header_count;
        *second = audio->data;
        *second_size = audio->size;
        return;
    }
    free_size = audio->size - audio->count;
    if (audio->size - audio->put >= free_size) {
        *first = audio->data + audio->put;
        *first_size = free_size;
        *second = NULL;
        *second_size = 0;
    } else {
        *first = audio->data + audio->put;
        *first_size = audio->size - audio->put;
        *second = audio->data;
        *second_size = free_size - (audio->size - audio->put);
    }
}

void MovieAudio_EndPut(MovieAudio *audio, int size) {
    u32 header_count;
    u32 header_left;
    u32 header_taken;

    if (audio->state == MOVIE_AUDIO_STATE_INIT) {
        header_count = audio->header_count;
        header_left = sizeof(audio->header) - header_count;
        header_taken = (header_left >= (u32)size) ? (u32)size : header_left;
        header_count += header_taken;
        audio->header_count = header_count;
        if (header_count >= sizeof(audio->header)) {
            audio->state = MOVIE_AUDIO_STATE_PRESET;
        }
        size -= header_taken;
    }
    audio->put = (audio->put + size) % audio->size;
    audio->count += size;
    audio->total_bytes += size;
}

s32 MovieAudio_IsPreset(MovieAudio *audio) {
    return audio->total_bytes_sent >= audio->iop_buffer_size;
}

void MovieAudio_Start(MovieAudio *audio) {
    sceSdRemote(1, 0x8010, 0xF80, 0x7FFF);
    sceSdRemote(1, 0x8010, 0x1080, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xD81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0xE81, 0x7FFF);
    sceSdRemote(1, 0x8010, 0x800, 0xC0);
    sceSdRemote(1, 0x8010, 0x801, 0xC);
    sceSdRemote(1, 0x80E0, 0, 0x10, audio->iop_buffer, (audio->iop_buffer_size / 512) * 512);
    audio->state = MOVIE_AUDIO_STATE_PLAY;
}


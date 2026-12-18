/* MPEG video decoder wrapper and libmpeg callbacks (videoDecCreate..videoDecTimeStamp). */
#include "gfx/movie.h"
#include "input/pad.h"
#include <eekernel.h>
#include <eeregs.h>
#include <libkernl_internal.h>
#include <stdint.h>
#include <stdio.h>

int MovieVideo_Init(MovieVideoDecoder *decoder, u8 *work_area, int work_area_size, u8 *data,
                    MovieDmaTag *tags, int block_count, MovieTimeStamp *stamps, int stamp_capacity) {
    sceMpegCreate(&decoder->mpeg, work_area, work_area_size);
    sceMpegAddCallback(&decoder->mpeg, 0, Movie_OnMpegError, NULL);
    sceMpegAddCallback(&decoder->mpeg, 1, Movie_OnMpegNoData, NULL);
    sceMpegAddCallback(&decoder->mpeg, 2, Movie_OnMpegStopDma, NULL);
    sceMpegAddCallback(&decoder->mpeg, 3, Movie_OnMpegRestartDma, NULL);
    sceMpegAddCallback(&decoder->mpeg, 4, Movie_OnMpegBackground, NULL);
    sceMpegAddCallback(&decoder->mpeg, 5, (sceMpegCallback)(void *)Movie_OnMpegTimeStamp, NULL);
    MovieVideo_ResetState(decoder);
    MovieStream_Init(&decoder->stream, data, tags, block_count, stamps, stamp_capacity);
    return 1;
}

void MovieVideo_SetDecodeMode(MovieVideoDecoder *decoder, int intra, int predicted, int bidirectional) {
    sceMpegSetDecodeMode(&decoder->mpeg, intra, predicted, bidirectional);
}

int MovieVideo_SetStream(MovieVideoDecoder *decoder, int type, int channel, sceMpegCallback callback,
                         void *data) {
    sceMpegAddStrCallback(&decoder->mpeg, type, channel, callback, data);
    return 1;
}

void MovieVideo_BeginPut(MovieVideoDecoder *decoder, u8 **first, s32 *first_size, u8 **second,
                         s32 *second_size) {
    MovieStream_BeginPut(&decoder->stream, first, first_size, second, second_size);
}

void MovieVideo_EndPut(MovieVideoDecoder *decoder, s32 size) {
    MovieStream_EndPut(&decoder->stream, size);
}

void MovieVideo_ResetState(MovieVideoDecoder *decoder) {
    decoder->state = MOVIE_VIDEO_STATE_RUNNING;
}

int MovieVideo_Delete(MovieVideoDecoder *decoder) {
    MovieStream_Delete(&decoder->stream);
    sceMpegDelete(&decoder->mpeg);
    return 1;
}

void MovieVideo_Abort(MovieVideoDecoder *decoder) {
    decoder->state = MOVIE_VIDEO_STATE_ABORT;
}

int MovieVideo_GetState(MovieVideoDecoder *decoder) {
    return decoder->state;
}

s32 MovieVideo_SetState(MovieVideoDecoder *decoder, s32 state) {
    s32 old_state;

    old_state = decoder->state;
    decoder->state = state;
    return old_state;
}

int MovieVideo_PutStamp(MovieVideoDecoder *decoder, s64 pts, s64 dts, u8 *start, s32 len) {
    MovieTimeStamp stamp;

    stamp.pts = pts;
    stamp.dts = dts;
    stamp.pos = start - decoder->stream.data;
    stamp.len = len;
    return MovieStream_PutStamp(&movie_decoder.stream, &stamp);
}

int MovieVideo_GetInputCount(MovieVideoDecoder *decoder) {
    return MovieStream_GetCount(&decoder->stream);
}

int MovieVideo_GetInputSpace(MovieVideoDecoder *decoder) {
    u8 *first;
    s32 first_size;
    u8 *second;
    s32 second_size;

    MovieVideo_BeginPut(decoder, &first, &first_size, &second, &second_size);
    return first_size + second_size;
}

int MovieVideo_Flush(MovieVideoDecoder *decoder) {
    MovieEndCode end_code = { { 0x00, 0x00, 0x01, 0xB7 } };
    u8 *first;
    s32 first_size;
    u8 *second;
    s32 second_size;
    int copied;

    MovieVideo_BeginPut(decoder, &first, &first_size, &second, &second_size);
    if (first_size + second_size < 4) {
        return 0;
    }
    copied = MovieVideo_CopyTwoAreas((u8 *)(uintptr_t)(((u32)(uintptr_t)first & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS), first_size,
                                     (u8 *)(uintptr_t)(((u32)(uintptr_t)second & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS), second_size,
                                     end_code.bytes, 4, NULL, 0);
    MovieVideo_EndPut(&movie_decoder, copied);
    MovieStream_Flush(&decoder->stream);
    if (decoder->state == MOVIE_VIDEO_STATE_RUNNING) {
        decoder->state = MOVIE_VIDEO_STATE_FLUSHED;
    }
    return 1;
}

int MovieVideo_IsFlushed(MovieVideoDecoder *decoder) {
    return MovieVideo_GetInputCount(decoder) == 0 && sceMpegIsRefBuffEmpty(&decoder->mpeg);
}

void MovieVideo_Main(void *decoder_argument) {
    MovieVideoDecoder *decoder = decoder_argument;

    MovieStream_Reset(&decoder->stream);
    MovieOut_Reset(&movie_out_buffer);
    MovieVideo_DecodeAll(decoder);
    while (movie_out_buffer.count != 0) {
    }
    MovieVideo_SetState(decoder, MOVIE_VIDEO_STATE_ENDED);
}

int MovieVideo_DecodeAll(MovieVideoDecoder *decoder) {
    int result = 1;
    MovieOutPicture *picture;

    while (!sceMpegIsEnd(&decoder->mpeg)) {
        if (MovieVideo_GetState(decoder) == MOVIE_VIDEO_STATE_ABORT) {
            result = -1;
            break;
        }
        while ((picture = MovieOut_GetWriteSlot(&movie_out_buffer)) == NULL) {
            Movie_Yield();
        }
        if (sceMpegGetPicture(&decoder->mpeg, (u32)(uintptr_t)picture, 0x460) < 0) {
            Movie_DebugPrint("sceMpegGetPicture() decode error");
        }
        MovieOut_Commit(&movie_out_buffer);
        Movie_Yield();
    }
    sceMpegReset(&decoder->mpeg);
    return result;
}

int Movie_OnMpegError(sceMpeg *mpeg, void *callback_data, void *user_data) {
    MovieErrorCallbackData *error = callback_data;

    (void)mpeg;
    (void)user_data;
    scePrintf("%s\n", error->err_message);
    return 1;
}

int Movie_OnMpegNoData(sceMpeg *mpeg, void *callback_data, void *user_data) {
    (void)mpeg;
    (void)callback_data;
    (void)user_data;
    Movie_PumpAudio();
    Movie_Yield();
    MovieStream_AddDma(&movie_decoder.stream);
    return 1;
}

int Movie_OnMpegStopDma(sceMpeg *mpeg, void *callback_data, void *user_data) {
    (void)mpeg;
    (void)callback_data;
    (void)user_data;
    MovieStream_StopDma(&movie_decoder.stream);
    return 1;
}

int Movie_OnMpegRestartDma(sceMpeg *mpeg, void *callback_data, void *user_data) {
    (void)mpeg;
    (void)callback_data;
    (void)user_data;
    MovieStream_RestartDma(&movie_decoder.stream);
    return 1;
}

int Movie_OnMpegBackground(sceMpeg *mpeg, void *callback_data, void *user_data) {
    (void)mpeg;
    (void)callback_data;
    (void)user_data;
    Pad_Update();
    Movie_PumpAudio();
    return 1;
}

int Movie_OnMpegTimeStamp(sceMpeg *mpeg, MovieStampCallbackData *callback_data, void *user_data) {
    MovieTimeStamp stamp;

    (void)mpeg;
    (void)user_data;
    MovieStream_GetStamp(&movie_decoder.stream, &stamp);
    callback_data->pts = stamp.pts;
    callback_data->dts = stamp.dts;
    return 1;
}


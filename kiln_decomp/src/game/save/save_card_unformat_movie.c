/* Memory card unformat state polling and MPEG movie playback setup and streaming loop. */
#include "common.h"
#include "core/game.h"
#include "eeregs.h"
#include "gfx/movie.h"
#include "input/pad.h"
#include "input/pad_poll.h"
#include "save/save_card_unformat_movie.h"
#include "save/save_ops.h"
#include "ui/ui_ops.h"
#include <eekernel.h>
#include <libmc.h>
#include <libmpeg.h>
#include <sifdev.h>

s32 save_mc_poll_unformat(void) {
    if (mc_save_work.current_op == 0) {
        mc_save_work.current_op = save_mc_step_unformat();
    }
    if (mc_save_work.mc_state != 0) {
        if (sceMcSync(1, &mc_save_work.sync_cmd, &mc_save_work.sync_result) == 1) {
            mc_save_work.sync_done = mc_save_work.sync_cmd;
        }
    }
    return (mc_save_work.current_op == -1) ? -1 : 0;
}

s32 save_mc_step_unformat(void) {
    s32 step_result = 0;

    if (mc_save_work.mc_state == 0) {
        if (McSave_UnformatCard() == 0) {
            mc_save_work.info_checked = 0;
            mc_save_work.mc_state = 0x11;
            mc_save_work.sync_done = 0;
        }
    }
    if (mc_save_work.mc_state == 0x11) {
        if (mc_save_work.sync_done != 0) {
            if (mc_save_work.sync_result == 0) {
                mc_save_work.sync_done = 0;
                mc_save_work.info_checked = 1;
                step_result = -1;
                mc_save_work.mc_state = 0;
            } else {
                step_result = (mc_save_work.sync_result < 0) ? 0xBB8 : 0;
            }
        }
        return step_result;
    }
    return 0;
}

s32 save_movie_stream_loop(MovieVideoDecoder *decoder, MovieReadBuffer *read_buf, s32 file_fd,
                           s32 file_size, s32 allow_skip) {
    u8 *put_dest;
    u8 *get_src;
    s32 remaining_read = file_size;
    s32 remaining_demux = file_size;
    s32 display_started = 0;
    s32 skip_released = 0;
    s32 skip_triggered = 0;

    while (remaining_demux >= 5 && MovieVideo_GetState(decoder) != MOVIE_VIDEO_STATE_ENDED) {
        if (allow_skip != 0) {
            if (skip_triggered == 0 && decoder->mpeg.frameCount >= 0xB) {
                input_poll_pad_and_rumble();
                pad_buttons_held.parts.low = pad_report.held;
                if (skip_released == 0) {
                    skip_released = ((pad_buttons_held.raw & (PAD_CROSS | PAD_START)) == 0);
                } else {
                    skip_triggered = ((pad_buttons_held.raw & (PAD_CROSS | PAD_START)) != 0);
                }
            }
            if (skip_triggered != 0 && decoder->mpeg.frameCount >= 0x10) {
                MovieVideo_Abort(&movie_decoder);
            }
        }

        if (MovieReadBuf_BeginPut(read_buf, &put_dest) > 0xFFFF && remaining_read > 0) {
            s32 bytes_read = sceRead(file_fd, put_dest, 0x10000);
            remaining_read -= bytes_read;
            MovieReadBuf_EndPut(read_buf, bytes_read);
        }

        Movie_Yield();

        {
            s32 avail_bytes = MovieReadBuf_BeginGet(read_buf, &get_src);
            if (avail_bytes > 0) {
                s32 demuxed_bytes = sceMpegDemuxPssRing(
                    &decoder->mpeg, get_src, avail_bytes, (s32)(s64)read_buf, read_buf->size);
                remaining_demux -= demuxed_bytes;
                MovieReadBuf_EndGet(read_buf, demuxed_bytes);
            }
        }

        if (display_started == 0 && MovieAudio_IsPreset(&movie_audio) != 0 &&
            MovieOut_IsFull(&movie_out_buffer) != 0) {
            display_started = 1;
            Movie_StartDisplay(1);
            MovieAudio_Start(&movie_audio);
        }
    }

    while (MovieVideo_Flush(decoder) == 0) {
        Movie_Yield();
    }

    while (MovieVideo_IsFlushed(decoder) == 0 &&
           MovieVideo_GetState(decoder) != MOVIE_VIDEO_STATE_ENDED) {
        Movie_Yield();
    }

    Movie_StopDisplay();
    MovieAudio_Reset(&movie_audio);
    return 1;
}

void save_movie_init_playback(s8 *file_path) {
    struct ThreadParam thread_param;
    s32 i;

    *D_CTRL |= D_CTRL_DMAE | D_CTRL_RELE;
    *D_STAT = 4;
    MovieReadBuf_Init(movie_work_buffers.read_buf);
    MovieDisplay_Init(&movie_display, 0, 0, 0x280, 0x1C0, 0x280, 0x1C0);
    MovieDisplay_Clear(&movie_display, 0);
    MovieVideo_Init(&movie_decoder, movie_work_buffers.mpeg_work, 0x13B800,
                    movie_work_buffers.stream_data, movie_work_buffers.stream_tags, 0x80,
                    movie_work_buffers.stamps, 0x280);
    MovieAudio_Init(&movie_audio, movie_work_buffers.audio_buf, 0xC000, 0x6000);
    MovieVideo_SetStream(&movie_decoder, 0, 0, (sceMpegCallback)Movie_VideoCallback,
                         movie_work_buffers.read_buf);
    MovieVideo_SetStream(&movie_decoder, 2, 0, (sceMpegCallback)Movie_AudioCallback,
                         movie_work_buffers.read_buf);
    MovieOut_Init(&movie_out_buffer,
                  (MovieOutPicture *)(u64)(((u32)(u64)movie_work_buffers.out_data &
                                            EE_PHYSICAL_ADDRESS_MASK) |
                                           EE_UNCACHED_ALIAS),
                  movie_work_buffers.out_tag, 5);

    for (i = 0; i < movie_out_buffer.size; i++) {
        MovieDisplay_BuildFieldPackets(&movie_display,
                                       (u32)(u64)movie_out_buffer.tag[i].field_packets[0],
                                       (u32)(u64)&movie_out_buffer.data[i], 0);
        MovieDisplay_BuildFieldPackets(&movie_display,
                                       (u32)(u64)movie_out_buffer.tag[i].field_packets[1],
                                       (u32)(u64)&movie_out_buffer.data[i], 1);
    }

    thread_param.entry = (void (*)(void *))Movie_IdleThread;
    thread_param.stack = movie_work_buffers.idle_stack;
    thread_param.stackSize = 0x800;
    thread_param.gpReg = _gp;
    thread_param.initPriority = 0;
    thread_param.option = 0;
    movie_idle_thread_id = CreateThread(&thread_param);
    StartThread(movie_idle_thread_id, NULL);

    thread_param.entry = MovieVideo_Main;
    thread_param.stack = movie_work_buffers.video_stack;
    thread_param.stackSize = 0x4000;
    thread_param.gpReg = _gp;
    thread_param.initPriority = 0;
    thread_param.option = 0;
    movie_video_thread_id = CreateThread(&thread_param);
    StartThread(movie_video_thread_id, &movie_decoder);

    movie_file_fd = Movie_OpenFileWithSize((char *)file_path, &movie_file_size);
    if (movie_file_fd < 0) {
        Movie_DebugPrint("File open error\n");
        Exit(1);
    }

    movie_decoder.intc_handler = AddIntcHandler(2, Movie_VblankHandler, 0);
    EnableIntc(2);
    movie_decoder.dmac_handler = AddDmacHandler(2, Movie_GifDmaHandler, 0);
    EnableDmac(2);
}

/* Movie playback teardown, idle thread loop, and debug logging. */
#include "common.h"
#include "gfx/movie.h"
#include "save/save_ops.h"
#include <eekernel.h>
#include <sifdev.h>
#include <stdio.h>

void Movie_StopPlayback(void) {
    MovieDisplay_Delete(&movie_display);
    MovieReadBuf_Delete(movie_work_buffers.read_buf);
    MovieOut_Delete(&movie_out_buffer);
    TerminateThread(movie_video_thread_id);
    DeleteThread(movie_video_thread_id);
    TerminateThread(movie_idle_thread_id);
    DeleteThread(movie_idle_thread_id);
    DisableDmac(2);
    RemoveDmacHandler(2, movie_decoder.dmac_handler);
    DisableIntc(2);
    RemoveIntcHandler(2, movie_decoder.intc_handler);
    MovieVideo_Delete(&movie_decoder);
    MovieAudio_Delete(&movie_audio);
    sceClose(movie_file_fd);
}

void Movie_IdleThread(void) {
    while (1) {
        Movie_Yield();
    }
}

void Movie_DebugPrint(char *message) {
    printf((const char *)str_movie_error_fmt, message);
}

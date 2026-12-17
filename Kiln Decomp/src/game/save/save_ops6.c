/* Movie arena bump allocator and stream playback entry points. */
#include <stdint.h>
#include "common.h"
#include "gfx/movie.h"
#include "save/save_ops.h"
#include <eekernel.h>
#include <stdio.h>

extern s32 save_movie_stream_loop(MovieVideoDecoder *decoder, MovieReadBuffer *read_buf, s32 file_fd,
                         s32 file_size, s32 allow_skip);
extern void save_movie_init_playback(s8 *file_path);

void MovieAlloc_Init(u32 base, u32 size) {
    movie_arena_bounds.base = base;
    movie_arena_bounds.current = base;
    movie_arena_bounds.limit = base + size - 1;
}

u32 MovieAlloc_Alloc(s32 size, u32 align) {
    u32 aligned = ((movie_arena_bounds.current + align - 1) / align) * align;

    if (movie_arena_bounds.limit < aligned) {
        scePrintf((char *)str_movie_alloc_buffer_over);
        return 0;
    }
    movie_arena_bounds.current = aligned + size;
    return aligned;
}

s32 Movie_PlayFile(const s8 *name, u32 buffer, u32 size, s32 allow_skip) {
    movie_main_thread_id = GetThreadId();
    MovieAlloc_Init(buffer, size);
    movie_work_buffers.idle_stack = (void *)(uintptr_t)MovieAlloc_Alloc(0x800, 0x40);
    movie_work_buffers.video_stack = (void *)(uintptr_t)MovieAlloc_Alloc(0x4000, 0x40);
    movie_work_buffers.mpeg_work = (u8 *)(uintptr_t)MovieAlloc_Alloc(0x13B800, 0x40);
    movie_work_buffers.audio_buf = (u8 *)(uintptr_t)MovieAlloc_Alloc(0xC000, 0x40);
    movie_work_buffers.stream_data = (u8 *)(uintptr_t)MovieAlloc_Alloc(0x40000, 0x40);
    movie_work_buffers.stream_tags = (MovieDmaTag *)(uintptr_t)MovieAlloc_Alloc(0x810, 0x40);
    movie_work_buffers.out_data = (MovieOutPicture *)(uintptr_t)MovieAlloc_Alloc(0x578000, 0x40);
    movie_work_buffers.out_tag = (MovieOutTag *)(uintptr_t)MovieAlloc_Alloc(0x29B440, 0x40);
    movie_work_buffers.stamps = (MovieTimeStamp *)(uintptr_t)MovieAlloc_Alloc(0x3C00, 0x40);
    movie_work_buffers.scratch_buf = MovieAlloc_Alloc(0x100, 0x40);
    movie_work_buffers.read_buf = (MovieReadBuffer *)(uintptr_t)MovieAlloc_Alloc(0x5000C, 0x40);
    Movie_RunStream(name, allow_skip);
    return 0;
}

s32 Movie_RunStream(const s8 *name, s32 allow_skip) {
    s8 file_path[256];

    sprintf((char *)file_path, (const char *)str_cdrom_file_path_fmt, name);
    save_movie_init_playback(file_path);
    save_movie_stream_loop(&movie_decoder, movie_work_buffers.read_buf, movie_file_fd, movie_file_size, allow_skip);
    Movie_StopPlayback();
    return movie_playback_result;
}

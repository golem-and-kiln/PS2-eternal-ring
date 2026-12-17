/* Memory card unformat polling and MPEG movie playback initialization/streaming. */
#ifndef ER_SAVE_SAVE_CARD_UNFORMAT_MOVIE_H
#define ER_SAVE_SAVE_CARD_UNFORMAT_MOVIE_H

#include "common.h"
#include "gfx/movie.h"

extern s32 movie_video_thread_id;
extern s32 movie_idle_thread_id;
extern char _gp[];

s32 save_mc_poll_unformat(void);
s32 save_mc_step_unformat(void);
s32 save_movie_stream_loop(MovieVideoDecoder *decoder, MovieReadBuffer *read_buf, s32 file_fd,
                           s32 file_size, s32 allow_skip);
void save_movie_init_playback(s8 *file_path);

#endif

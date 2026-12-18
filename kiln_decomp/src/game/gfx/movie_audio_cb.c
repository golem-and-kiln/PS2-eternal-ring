/* MPEG audio stream demux callback (pcmCallback). */
#include "gfx/movie.h"

int Movie_AudioCallback(sceMpeg *mpeg, MovieStreamCallbackData *stream_data, MovieReadBuffer *read_buffer) {
    u8 *first_dest;
    int first_dest_size;
    u8 *second_dest;
    int second_dest_size;
    u8 *first_src;
    int second_src_size;
    int remaining;
    int first_src_size;
    u8 *end;
    int ring_size;
    int copied;

    (void)mpeg;
    ring_size = read_buffer->size;
    remaining = stream_data->len - 4;
    end = read_buffer->data + ring_size;
    first_src = stream_data->data + 4;
    if (first_src >= end) {
        first_src -= ring_size;
    }
    first_src_size = end - first_src;
    first_src_size = (remaining < first_src_size) ? remaining : first_src_size;
    second_src_size = remaining - first_src_size;
    MovieAudio_BeginPut(&movie_audio, &first_dest, &first_dest_size, &second_dest, &second_dest_size);
    copied = Movie_CopyTwoAreas(first_dest, first_dest_size, second_dest, second_dest_size, first_src,
                                first_src_size, read_buffer->data, second_src_size);
    MovieAudio_EndPut(&movie_audio, copied);
    return copied > 0;
}

/* SPU2 IOP audio play-cursor free-space helper (getAreaIOP). */
#include "gfx/movie.h"

void MovieAudio_GetIopSpace(int *first, int *first_size, int *second, int *second_size, MovieAudio *audio,
                            int play_pos) {
    int buffer_size = audio->iop_buffer_size;
    int last_pos = audio->iop_last_pos;
    int free_size;

    free_size = (((play_pos + buffer_size) - last_pos) - 0x200) % buffer_size;
    free_size = (free_size / 512) * 512;
    if ((buffer_size - last_pos) >= free_size) {
        *first = audio->iop_buffer + audio->iop_last_pos;
        *first_size = free_size;
        *second = 0;
        *second_size = 0;
        return;
    }
    *first = audio->iop_buffer + audio->iop_last_pos;
    *first_size = audio->iop_buffer_size - audio->iop_last_pos;
    *second = audio->iop_buffer;
    *second_size = free_size - (audio->iop_buffer_size - audio->iop_last_pos);
}

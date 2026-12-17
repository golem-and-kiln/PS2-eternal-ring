/* Movie file read ring buffer consumption helper (readBufEndGet). */
#include "gfx/movie.h"

int MovieReadBuf_EndGet(MovieReadBuffer *buffer, int size) {
    int taken = buffer->count;

    if (size < taken) {
        taken = size;
    }
    buffer->count -= taken;
    return taken;
}

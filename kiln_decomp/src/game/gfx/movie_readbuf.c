/* Movie file read ring buffer (readBufCreate..readBufEndPut). */
#include "gfx/movie.h"

void MovieReadBuf_Init(MovieReadBuffer *buffer) {
    buffer->put = buffer->count = 0;
    buffer->size = sizeof(buffer->data);
}

void MovieReadBuf_Delete(MovieReadBuffer *buffer) {
    (void)buffer;
}

int MovieReadBuf_BeginPut(MovieReadBuffer *buffer, u8 **dest) {
    int free_size = buffer->size - buffer->count;

    if (free_size != 0) {
        *dest = buffer->data + buffer->put;
    }
    return free_size;
}

int MovieReadBuf_EndPut(MovieReadBuffer *buffer, int size) {
    int accepted = buffer->size - buffer->count;

    if (size < accepted) {
        accepted = size;
    }
    buffer->put = (buffer->put + accepted) % buffer->size;
    buffer->count += accepted;
    return accepted;
}

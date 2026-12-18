/* Movie decoded-picture output ring buffer (voBufCreate..voBufDecCount). */
#include "gfx/movie.h"
#include <eekernel.h>

void MovieOut_Init(MovieOutBuffer *buffer, MovieOutPicture *data, MovieOutTag *tag, s32 size) {
    buffer->data = data;
    buffer->tag = tag;
    buffer->size = size;
    buffer->count = 0;
    buffer->write = 0;
    if (size > 0) {
        do {
            tag->status = MOVIE_OUT_STATUS_EMPTY;
            size--;
            tag++;
        } while (size != 0);
    }
}

void MovieOut_Delete(MovieOutBuffer *buffer) {
    (void)buffer;
}

void MovieOut_Reset(MovieOutBuffer *buffer) {
    buffer->count = 0;
    buffer->write = 0;
}

s32 MovieOut_IsFull(MovieOutBuffer *buffer) {
    return buffer->count == buffer->size;
}

void MovieOut_Commit(MovieOutBuffer *buffer) {
    DisableDmac(2);
    DisableIntc(2);
    buffer->tag[buffer->write].status = MOVIE_OUT_STATUS_FULL;
    buffer->count++;
    buffer->write = (buffer->write + 1) % buffer->size;
    EnableDmac(2);
    EnableIntc(2);
}

MovieOutPicture *MovieOut_GetWriteSlot(MovieOutBuffer *buffer) {
    return MovieOut_IsFull(buffer) ? NULL : buffer->data + buffer->write;
}

s32 MovieOut_IsEmpty(MovieOutBuffer *buffer) {
    return buffer->count == 0;
}

MovieOutTag *MovieOut_GetOldestTag(MovieOutBuffer *buffer) {
    return MovieOut_IsEmpty(buffer) ? NULL : buffer->tag + (buffer->write - buffer->count + buffer->size) % buffer->size;
}

void MovieOut_DropOldest(MovieOutBuffer *buffer) {
    if (buffer->count > 0) {
        buffer->count--;
    }
}

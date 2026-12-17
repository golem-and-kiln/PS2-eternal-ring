/* Movie file read ring buffer read pointer accessor (0x001C73A8). */
#include "common.h"
#include "core/core_w44_j.h"

s32 MovieReadBuf_BeginGet(MovieReadBuffer *buffer, u8 **src) {
    if (buffer->count != 0) {
        *src = buffer->data + (buffer->put - buffer->count + buffer->size) % buffer->size;
    }
    /* match: force reload of buffer->count after *src write */
    return ((volatile MovieReadBuffer *)buffer)->count;
}

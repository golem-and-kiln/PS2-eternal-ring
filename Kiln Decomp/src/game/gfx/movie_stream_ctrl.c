/* Video elementary-stream DMA ring buffer control (viBufDelete..viBufFlush). */
#include "gfx/movie.h"
#include <eekernel.h>
#include <eeregs.h>

int MovieStream_Delete(MovieStreamBuffer *stream) {
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema(stream->sema);
    return 1;
}

int MovieStream_IsActive(MovieStreamBuffer *stream) {
    s32 is_active;

    WaitSema(stream->sema);
    is_active = stream->is_active;
    SignalSema(stream->sema);
    return is_active;
}

int MovieStream_GetCount(MovieStreamBuffer *stream) {
    int count;

    WaitSema(stream->sema);
    count = (stream->dma_count << 11) + stream->read_bytes;
    SignalSema(stream->sema);
    return count;
}

void MovieStream_Flush(MovieStreamBuffer *stream) {
    WaitSema(stream->sema);
    stream->read_bytes = (stream->read_bytes + 0x7FF) / 0x800 * 0x800;
    SignalSema(stream->sema);
}

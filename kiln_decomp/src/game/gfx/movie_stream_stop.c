/* Video elementary-stream DMA halt and state save (viBufStopDMA). */
#include "gfx/movie.h"
#include <eekernel.h>
#include <eeregs.h>

int MovieStream_StopDma(MovieStreamBuffer *stream) {
    WaitSema(stream->sema);
    stream->is_active = FALSE;
    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    stream->saved.d4_madr = *D4_MADR;
    stream->saved.d4_tadr = *D4_TADR;
    stream->saved.d4_qwc = *D4_QWC;
    stream->saved.d4_chcr = *D4_CHCR;
    while (*IPU_CTRL & IPU_CTRL_OFC_MASK) {
    }
    Movie_SetD3Chcr(0);
    stream->saved.d3_madr = *D3_MADR;
    stream->saved.d3_qwc = *D3_QWC;
    stream->saved.d3_chcr = *D3_CHCR;
    stream->saved.ipu_bp = *IPU_BP;
    stream->saved.ipu_ctrl = *IPU_CTRL;
    SignalSema(stream->sema);
    return TRUE;
}

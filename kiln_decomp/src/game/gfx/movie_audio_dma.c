/* Synchronous EE-to-IOP SIF DMA transfer for movie PCM audio (sendToIOP). */
#include "gfx/movie.h"
#include <eekernel.h>
#include <sifrpc.h>
#include <stdint.h>

int Movie_SendToIop(void *dest, void *src, int size) {
    sceSifDmaData dma;
    int dma_id;

    if (size <= 0) {
        return 0;
    }
    dma.src = (u32)(uintptr_t)src;
    dma.dest = (u32)(uintptr_t)dest;
    dma.size = size;
    dma.u.attr = 0;
    FlushCache(0);
    dma_id = sceSifSetDma(&dma, 1);
    do {
    } while (sceSifDmaStat(dma_id) >= 0);
    return size;
}

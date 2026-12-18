/* VU1 microprogram VIF1 DMA uploader. */
#include "common.h"
#include "eeregs.h"
#include <libdma.h>
#include <stdint.h>
#include "gfx/vu1_upload.h"

#define SEND_VU1_PROGRAM(program_addr)       \
    channel = sceDmaGetChan(1);              \
    channel->chcr |= D_CHCR_TTE;             \
    sceDmaSend(channel, (u32)(uintptr_t)(program_addr)); \
    while (*D1_CHCR & D_CHCR_STR) {          \
    }

void Vu1_UploadMicroprograms(void) {
    DmaChan *channel;

    SEND_VU1_PROGRAM(vu1_microprogram_1);
    SEND_VU1_PROGRAM(vu1_microprogram_2);
    SEND_VU1_PROGRAM(vu1_microprogram_0);
    SEND_VU1_PROGRAM(vu1_microprogram_3);
}

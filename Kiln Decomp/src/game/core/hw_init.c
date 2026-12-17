/* EE hardware, GS, DMA, VIF/VU, memory card, and ERDATA.BIN startup initialization. */
#include "common.h"
#include "core/hw_init.h"
#include "core/iop_boot.h"

/* Boots IOP drivers, mounts ERDATA.BIN, and resets PS2 GS, DMAC, VIF/VU, MC, and audio hardware. */
void Boot_InitHardware(void) {
    Boot_InitIopAndModules();

    save_card_b_cd_search_file("\\ERDATA.BIN;1");
    save_card_b_cd_read_header(cd_archive_state[0], cd_archive_entries);

    sceMcInit();
    sceDevVif0Reset();
    sceDevVu0Reset();
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceDmaReset(1);
    sceGsResetPath();
    sceGsResetGraph(0, GS_MODE_INTERLACE_ON, GS_MODE_NTSC, GS_MODE_FRAME);
    sceSdRemoteInit();
    sceSifInitIopHeap();
}

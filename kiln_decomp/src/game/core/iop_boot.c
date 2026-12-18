/* IOP reset, SIF RPC startup, and IOP module loading for Eternal Ring. */
#include "common.h"
#include "core/iop_boot.h"

/* Reboots the IOP with IOPRP165.IMG, initializes SIF/CD-DVD/FS, and loads all game IRX drivers. */
void Boot_InitIopAndModules(void) {
    sceSifInitRpc(0);
    save_card_b_cd_init();
    sceCdMmode(SCE_CD_DVD);

    while (!sceSifRebootIop("cdrom0:\\IOPRP165.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }

    sceSifInitRpc(0);
    save_card_b_cd_init();
    sceCdMmode(SCE_CD_DVD);
    sceFsReset();

    sceSifLoadModule("cdrom0:\\IOP\\SIO2MAN.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\PADMAN.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\MCMAN.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\MCSERV.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\LIBSD.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\MODMIDI.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\MODHSYN.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\SDRDRV.IRX;1", 0, "");
    sceSifLoadModule("cdrom0:\\IOP\\FSIOPSND.IRX;1", 0, "");

    printf("a\n");
}

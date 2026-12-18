#include "common.h"
#include "libdev/libdev_ops.h"

u32 *script_vm_skip_op(u32 *code_ptr) {
    u8 *bytes = (u8 *)code_ptr;
    u32 word = *(u32 *)bytes;
    u32 arg = word & 0xFFFF;

    bytes += 4;
    switch (word >> 16) {
    case 0x190:
    case 0x191:
    case 0x194:
    case 0x195:
    case 0x197:
        break;
    case 0x192:
        bytes += ((s32)arg >> 8) * 0x14 + 4;
        break;
    case 0x196:
        bytes += arg * 4;
        break;
    case 0x19D:
        bytes += arg * 4 + 4;
        break;
    default:
        bytes += arg * 8;
        break;
    }
    return (u32 *)bytes;
}

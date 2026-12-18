#include "common.h"
#include "libdev/libdev_ops.h"

s32 script_vm_is_active(s32 slot_idx) {
    return script_vm_contexts[slot_idx].script_id != 0;
}

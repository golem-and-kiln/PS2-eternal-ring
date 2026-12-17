/* Memory card info request helper. */
#include "common.h"
#include "ui/ui_ops.h"

/* Issues an asynchronous sceMcGetInfo request for the active port/slot. */
s32 McSave_RequestCardInfo(void) {
    return sceMcGetInfo(mc_save_work.port,
                        mc_save_work.slot,
                        &mc_save_work.card_type,
                        &mc_save_work.free_blocks,
                        &mc_save_work.card_format);
}

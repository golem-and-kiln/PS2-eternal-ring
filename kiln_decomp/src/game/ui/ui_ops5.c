/* Memory card format helper. */
#include "common.h"
#include "ui/ui_ops.h"

/* Issues an asynchronous memory card format request. */
s32 McSave_FormatCard(void) {
    return sceMcFormat(mc_save_work.port, mc_save_work.slot);
}

/* Memory card unformat request wrapper. */
#include "common.h"
#include "ui/ui_ops.h"
#include "save/save_ops.h"
#include <libmc.h>

s32 McSave_UnformatCard(void) {
    return sceMcUnformat(mc_save_work.port, mc_save_work.slot);
}

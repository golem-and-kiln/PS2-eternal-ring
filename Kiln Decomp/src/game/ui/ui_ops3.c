/* Memory card directory request and callback stub. */
#include "common.h"
#include "ui/ui_ops.h"

/* Requests the Eternal Ring save directory listing from the memory card. */
s32 McSave_RequestDir(void) {
    return sceMcGetDir(mc_save_work.port,
                       mc_save_work.slot,
                       (char *)mc_save_dir_pattern_str,
                       0,
                       8,
                       mc_save_work.dir);
}

/* Empty memory card callback stub. */
void McSave_Noop(void) {
}

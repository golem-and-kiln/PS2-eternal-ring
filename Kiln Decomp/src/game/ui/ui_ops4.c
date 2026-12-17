/* Memory card file open, read, write, and close wrappers. */
#include "common.h"
#include "ui/ui_ops.h"

/* Opens a memory card file for writing/creation. */
s32 McSave_OpenWriteFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 0x203);
}

/* Opens a memory card file for reading. */
s32 McSave_OpenReadFile(char *path) {
    return sceMcOpen(mc_save_work.port, mc_save_work.slot, path, 1);
}

/* Writes size bytes from buf to the open memory card file descriptor. */
s32 McSave_WriteFile(void *buf, s32 size) {
    return sceMcWrite(mc_save_work.mc_fd, buf, size);
}

/* Reads size bytes into buf from the open memory card file descriptor. */
s32 McSave_ReadFile(void *buf, s32 size) {
    return sceMcRead(mc_save_work.mc_fd, buf, size);
}

/* Closes the open memory card file descriptor. */
s32 McSave_CloseFile(void) {
    return sceMcClose(mc_save_work.mc_fd);
}

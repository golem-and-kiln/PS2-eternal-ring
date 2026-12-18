/* Single TM2 texture chunk traversal and guarded upload entry. */
#include "gfx/texture.h"
#include "core/guard_stubs.h"

char *Texture_UploadChunkGuarded(int guard_flag, char *chunk, int upload) {
    char *next;

    System_GuardCheckStubA(guard_flag, chunk);
    next = Texture_UploadChunk(chunk, upload);
    return next;
}

char *Texture_UploadChunk(char *chunk, int upload) {
    TextureHeader *header = (TextureHeader *)chunk;

    if (upload) {
        Texture_LoadTm2(header);
    }
    return chunk + header->data_offset;
}

static void Texture_UnusedStub(void) __attribute__((unused));
static void Texture_UnusedStub(void) {
}

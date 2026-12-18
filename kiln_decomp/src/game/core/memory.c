/* Core 32-bit word zero and copy helpers. */
#include "core/memory.h"

void Memory_ZeroWords(void *dst, s32 word_count) {
    u32 *cursor = (u32 *)dst;
    u32 remaining = word_count;

    while (remaining-- != 0) {
        *cursor++ = 0;
    }
}

void Memory_CopyWords(void *dst, const void *src, s32 word_count) {
    u32 *dst_words = (u32 *)dst;
    const u32 *src_words = (const u32 *)src;
    u32 remaining = word_count;

    while (remaining-- != 0) {
        *dst_words++ = *src_words++;
    }
}

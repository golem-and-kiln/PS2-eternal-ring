/* Texture chunk headers, chunk tables, and GS VRAM upload helpers. */
#ifndef ER_GFX_TEXTURE_H
#define ER_GFX_TEXTURE_H

#include "common.h"

typedef struct {
    int data_offset;
    int image_size;
    char pad08[0x04];
    int second_clut_offset;
    u64 tex0;
    u64 tex1;
    u8 image[0];
} TextureHeader;

typedef struct {
    u64 base_pointer : 14;
    u64 buffer_width : 6;
    u64 pixel_format : 6;
    u64 width_log2 : 4;
    u64 height_log2 : 4;
    u64 has_alpha : 1;
    u64 function : 2;
    u64 clut_pointer : 14;
    u64 clut_format : 4;
    u64 clut_mode : 1;
    u64 clut_offset : 5;
    u64 clut_load : 3;
} TextureTex0Bits;

typedef struct {
    int packet_size;
    u32 entry_count;
    int spare_word_a;
    int spare_word_b;
} TextureTableHeader;

typedef struct {
    int offset;
    int spare_word_a;
    int spare_word_b;
    int disabled;
} TextureTableEntry;

char *Texture_UploadChunkGuarded(int guard_flag, char *chunk, int upload);
char *Texture_UploadChunk(char *chunk, int upload);
void Texture_LoadTm2(TextureHeader *header);
void Texture_SendTexFlush(void);
char *Texture_UploadTableGuarded(int guard_flag, char *base, int upload);
char *Texture_UploadTableMode1(int guard_flag, char *base, int upload);
char *Texture_UploadTable(char *base, int upload);

#endif

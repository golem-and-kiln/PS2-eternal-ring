/* Movie audio/video ring-buffer DMA transfers, GS field packet building, and timestamp queries. */
#include "common.h"
#include "gfx/movie_stream_dma_packets.h"
#include "eeregs.h"
#include <eekernel.h>
#include <stdint.h>
#include <stddef.h>

static u8 *gfx_movie_uncached_ptr(u8 *addr) {
    return (u8 *)(uintptr_t)(((u32)(uintptr_t)addr & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS);
}

s32 MovieAudio_SendTwoAreas(u8 *first_dest, s32 first_dest_size, u8 *second_dest, s32 second_dest_size,
                            u8 *first_src, s32 first_src_size, u8 *second_src, s32 second_src_size) {
    s32 total_dest = first_dest_size + second_dest_size;
    s32 total_src = first_src_size + second_src_size;
    s32 dest_rem;

    if (total_dest < total_src) {
        s32 overflow = total_src - total_dest;

        if (overflow < second_src_size) {
            second_src_size -= overflow;
        } else {
            first_src_size -= overflow - second_src_size;
            second_src_size = 0;
        }
    }

    dest_rem = first_dest_size - first_src_size;
    if (first_src_size >= first_dest_size) {
        Movie_SendToIop(first_dest, first_src, first_dest_size);
        Movie_SendToIop(second_dest, first_src + first_dest_size, first_src_size - first_dest_size);
        Movie_SendToIop(second_dest + (first_src_size - first_dest_size), second_src, second_src_size);
    } else if (second_src_size >= dest_rem) {
        Movie_SendToIop(first_dest, first_src, first_src_size);
        Movie_SendToIop(first_dest + first_src_size, second_src, dest_rem);
        Movie_SendToIop(second_dest, second_src + dest_rem, second_src_size - dest_rem);
    } else {
        Movie_SendToIop(first_dest, first_src, first_src_size);
        Movie_SendToIop(first_dest + first_src_size, second_src, second_src_size);
    }

    return first_src_size + second_src_size;
}

void MovieDisplay_BuildFieldPackets(MovieDisplay *display, u32 packet_start, u32 picture, s32 field) {
    s32 screen_rect[4];
    s32 texture_rect[4];
    s32 pic_w = display->picture_width;
    s32 pic_h = display->picture_height;
    s32 mb_cols = pic_w >> 4;
    s32 mb_rows = pic_h >> 4;
    s32 field_height = display->height / 2;
    s32 width = display->width;
    s32 tex_bw = (width + 63) / 64;
    s32 tex_bh = (field_height + 31) / 32;
    s32 tex_base = tex_bh * (tex_bw * 64);
    s32 packet = (s32)((packet_start & EE_PHYSICAL_ADDRESS_MASK) | EE_UNCACHED_ALIAS);
    s32 col;
    s32 row;

    if (field == 0) {
        screen_rect[0] = display->screen_x * 16;
        screen_rect[1] = (display->screen_y + (tex_bh * 32)) * 16;
        screen_rect[2] = width * 16;
        screen_rect[3] = field_height * 16;
        texture_rect[0] = 8;
        texture_rect[1] = 24;
        texture_rect[2] = pic_w * 16;
        texture_rect[3] = pic_h * 16;

        packet = GsPacket_AddDmaTag(packet, 0, 0, 0, MOVIE_DMA_TAG_ID_CNT, 0, 3);
        packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 0, 2);
        packet = GsPacket_AddBitbltbuf(packet, (u32)tex_base, (u32)tex_bw, 0);
        packet = GsPacket_AddTrxreg(packet, 16, 16);

        for (col = 0; col < mb_cols; col++) {
            for (row = 0; row < mb_rows; row++) {
                packet = GsPacket_AddDmaTag(packet, 0, 0, 0, MOVIE_DMA_TAG_ID_CNT, 0, 4);
                packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 0, 2);
                packet = GsPacket_AddTrxpos(packet, 0, (u32)(col * 16), (u32)(row * 16));
                packet = GsPacket_AddTrxdir(packet, 0);
                packet = GsPacket_AddGifTag(packet, 0, 0, 2, 0, 0, 0, 0x40);
                packet = GsPacket_AddDmaTag(packet, 0, picture & EE_PHYSICAL_ADDRESS_MASK, 0,
                                            MOVIE_DMA_TAG_ID_REF, 0, 0x40);
                picture += 0x400;
            }
        }
    } else {
        screen_rect[0] = display->screen_x * 16;
        screen_rect[1] = display->screen_y * 16;
        screen_rect[2] = width * 16;
        screen_rect[3] = field_height * 16;
        texture_rect[0] = 8;
        texture_rect[1] = 8;
        texture_rect[2] = pic_w * 16;
        texture_rect[3] = pic_h * 16;
    }

    packet = GsPacket_AddDmaTag(packet, 0, 0, 0, 7, 0, 9);
    packet = GsPacket_AddGifTag(packet, 0xE, 1, 0, 0, 0, 1, 8);
    packet = GsPacket_AddTexflush(packet);
    packet = GsPacket_AddTex0(packet, (u32)tex_base, (u32)tex_bw, 0, 10, 10, 0, 1, 0, 0, 0, 0, 0);
    packet = GsPacket_AddTex1(packet, 0, 0, 1, 1, 0, 0, 0);
    GsPacket_AddTexturedSprite(packet, screen_rect, texture_rect);
}

s32 Movie_VideoCallback(sceMpeg *mpeg, MovieStreamCallbackData *stream_data, MovieReadBuffer *read_buffer) {
    u8 *first_dest;
    s32 first_dest_size;
    u8 *second_dest;
    s32 second_dest_size;
    u32 first_src_size;
    u32 second_src_size;
    s32 copied;

    (void)mpeg;
    first_src_size = (u32)((read_buffer->data + read_buffer->size) - stream_data->data);
    if (stream_data->len < first_src_size) {
        first_src_size = stream_data->len;
    }
    second_src_size = stream_data->len - first_src_size;

    MovieVideo_BeginPut(&movie_decoder, &first_dest, &first_dest_size, &second_dest, &second_dest_size);
    copied = Movie_CopyTwoAreas(gfx_movie_uncached_ptr(first_dest), first_dest_size,
                                gfx_movie_uncached_ptr(second_dest), second_dest_size,
                                stream_data->data, (s32)first_src_size,
                                read_buffer->data, (s32)second_src_size);
    if (copied > 0 &&
        MovieVideo_PutStamp(&movie_decoder, stream_data->pts, stream_data->dts, first_dest, copied) == 0) {
        Movie_DebugPrint("pts buffer overflow\n");
    }
    MovieVideo_EndPut(&movie_decoder, copied);
    return copied > 0;
}

s32 Movie_CopyTwoAreas(u8 *first_dest, s32 first_dest_size, u8 *second_dest, s32 second_dest_size,
                       u8 *first_src, s32 first_src_size, u8 *second_src, s32 second_src_size) {
    s32 dest_rem;

    if ((first_dest_size + second_dest_size) < (first_src_size + second_src_size)) {
        return 0;
    }

    dest_rem = first_dest_size - first_src_size;
    if (first_src_size >= first_dest_size) {
        __builtin_memcpy(first_dest, first_src, (size_t)first_dest_size);
        __builtin_memcpy(second_dest, first_src + first_dest_size, (size_t)(first_src_size - first_dest_size));
        __builtin_memcpy(second_dest + (first_src_size - first_dest_size), second_src, (size_t)second_src_size);
    } else if (second_src_size >= dest_rem) {
        __builtin_memcpy(first_dest, first_src, (size_t)first_src_size);
        __builtin_memcpy(first_dest + first_src_size, second_src, (size_t)dest_rem);
        __builtin_memcpy(second_dest, second_src + dest_rem, (size_t)(second_src_size - dest_rem));
    } else {
        __builtin_memcpy(first_dest, first_src, (size_t)first_src_size);
        __builtin_memcpy(first_dest + first_src_size, second_src, (size_t)second_src_size);
    }

    return first_src_size + second_src_size;
}

s32 MovieStream_AddDma(MovieStreamBuffer *stream) {
    u32 chcr;
    s32 finished;
    s32 blocks_to_add;
    s32 next_block;
    s32 was_extended = 0;
    s32 block_idx;

    WaitSema(stream->sema);
    if (stream->is_active == 0) {
        Movie_DebugPrint("DMA ADD not active\n");
        return 0;
    }

    Movie_SetD4Chcr(D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN);
    chcr = (u32)*D4_CHCR;
    finished = (MovieStream_GetBlockIndex(stream, (u32)*D4_MADR) + stream->block_count - stream->dma_start) %
               stream->block_count;
    stream->dma_count -= finished;
    stream->dma_start = (stream->dma_start + finished) % stream->block_count;

    blocks_to_add = stream->read_bytes / MOVIE_STREAM_BLOCK_SIZE;
    stream->read_bytes -= blocks_to_add * MOVIE_STREAM_BLOCK_SIZE;
    next_block = (stream->dma_start + stream->dma_count) % stream->block_count;

    if (blocks_to_add > 0) {
        s32 prev_block = (stream->dma_start + stream->dma_count + stream->block_count - 1) % stream->block_count;

        was_extended = 1;
        Movie_SetDmaTag((MovieDmaTag *)stream->tags + prev_block,
                        (u32)(uintptr_t)(stream->data + (prev_block * MOVIE_STREAM_BLOCK_SIZE)),
                        MOVIE_DMA_TAG_ID_REF, MOVIE_STREAM_BLOCK_QWC);
    }

    for (block_idx = 0; block_idx < blocks_to_add; block_idx++) {
        u32 tag_id = (block_idx != blocks_to_add - 1) ? MOVIE_DMA_TAG_ID_REF : MOVIE_DMA_TAG_ID_END;

        Movie_SetDmaTag((MovieDmaTag *)stream->tags + next_block,
                        (u32)(uintptr_t)(stream->data + (next_block * MOVIE_STREAM_BLOCK_SIZE)),
                        tag_id, MOVIE_STREAM_BLOCK_QWC);
        next_block = (next_block + 1) % stream->block_count;
    }

    stream->dma_count += blocks_to_add;
    if (stream->dma_count != 0) {
        if (was_extended != 0) {
            chcr = (chcr & ~D_CHCR_TAG_ID_BITS) | DMA_TAG_ID_REF;
        }
        Movie_SetD4Chcr((s32)(chcr | D_CHCR_STR));
    }

    SignalSema(stream->sema);
    return 1;
}

s32 MovieStream_RestartDma(MovieStreamBuffer *stream) {
    u32 ipu_bp = stream->saved.ipu_bp;
    u32 bp_bit = ipu_bp & MOVIE_IPU_BP_BIT_MASK;
    u32 rewind_qwc = ((ipu_bp >> MOVIE_IPU_BP_FP_SHIFT) & MOVIE_IPU_BP_FP_MASK) +
                     ((ipu_bp >> MOVIE_IPU_BP_IFC_SHIFT) & MOVIE_IPU_BP_IFC_MASK);
    u32 d4_madr = stream->saved.d4_madr - (rewind_qwc * 16);
    u32 d4_qwc = stream->saved.d4_qwc + rewind_qwc;
    u32 d4_chcr = stream->saved.d4_chcr | D_CHCR_STR;
    u32 d4_tadr = stream->saved.d4_tadr;
    u32 data_base;
    u32 tags_base;

    WaitSema(stream->sema);
    data_base = (u32)(uintptr_t)stream->data;
    tags_base = (u32)(uintptr_t)stream->tags;

    if (d4_madr < data_base) {
        s32 block_count = stream->block_count;
        u32 data_size = (u32)(block_count << MOVIE_STREAM_BLOCK_SHIFT);
        u32 saved_madr = stream->saved.d4_madr;
        u32 tag_id = MOVIE_DMA_TAG_ID_END;
        s32 offset;

        d4_qwc = (data_base - d4_madr) >> 4;
        d4_tadr = tags_base & EE_PHYSICAL_ADDRESS_MASK;
        d4_madr += data_size;
        if (saved_madr != data_base && saved_madr != data_base + data_size) {
            tag_id = MOVIE_DMA_TAG_ID_REF;
        }
        d4_chcr = (stream->saved.d4_chcr & ~D_CHCR_TAG_ID_BITS) | (tag_id << MOVIE_DMA_TAG_ID_SHIFT) | D_CHCR_STR;
        offset = (block_count - stream->dma_start) % block_count;
        if (offset < 0 || offset >= stream->dma_count) {
            stream->dma_start = block_count - 1;
            stream->dma_count += 1;
        }
    } else {
        s32 saved_block = MovieStream_GetBlockIndex(stream, stream->saved.d4_madr);
        s32 new_block = MovieStream_GetBlockIndex(stream, d4_madr);

        if (saved_block != new_block) {
            s32 block_count = stream->block_count;
            u32 data_size = (u32)(block_count << MOVIE_STREAM_BLOCK_SHIFT);
            u32 saved_aligned = data_base + ((stream->saved.d4_madr - data_base) % data_size);
            s32 end_block = (stream->dma_start + stream->dma_count) % block_count;
            u32 end_addr = data_base + (u32)(end_block << MOVIE_STREAM_BLOCK_SHIFT);
            u32 tag_id = (saved_aligned == end_addr) ? MOVIE_DMA_TAG_ID_END : MOVIE_DMA_TAG_ID_REF;
            s32 offset = (new_block + block_count - stream->dma_start) % block_count;

            d4_qwc = (data_base + (u32)(saved_block << MOVIE_STREAM_BLOCK_SHIFT) - d4_madr) >> 4;
            d4_tadr = (tags_base + (u32)(saved_block * 16)) & EE_PHYSICAL_ADDRESS_MASK;
            d4_chcr = (stream->saved.d4_chcr & ~D_CHCR_TAG_ID_BITS) | (tag_id << MOVIE_DMA_TAG_ID_SHIFT) | D_CHCR_STR;
            if (offset < 0 || offset >= stream->dma_count) {
                stream->dma_start = new_block;
                stream->dma_count += 1;
            }
        }
    }

    if (stream->saved.d3_madr != 0 && stream->saved.d3_qwc != 0) {
        *D3_MADR = (s32)stream->saved.d3_madr;
        *D3_QWC = (s32)stream->saved.d3_qwc;
        Movie_SetD3Chcr((s32)(stream->saved.d3_chcr | D_CHCR_STR));
    }

    if (stream->dma_count != 0) {
        while (*IPU_CTRL < 0) {
        }
        *IPU_CMD = (s32)bp_bit;
        while (*IPU_CTRL < 0) {
        }
    }

    *D4_MADR = (s32)d4_madr;
    *D4_TADR = (s32)d4_tadr;
    *D4_QWC = (s32)d4_qwc;
    if (stream->dma_count != 0) {
        Movie_SetD4Chcr((s32)d4_chcr);
    }

    *IPU_CTRL = (s32)stream->saved.ipu_ctrl;
    stream->is_active = TRUE;
    SignalSema(stream->sema);
    return 1;
}

s32 MovieStream_IsStampAt(MovieStreamBuffer *stream, s32 stop) {
    s32 data_size = stream->block_count << MOVIE_STREAM_BLOCK_SHIFT;
    s32 stamp_count = stream->stamp_count;
    s32 found = 0;

    if (stamp_count > 0) {
        s32 capacity = stream->stamp_capacity;
        s32 read_start = (stream->stamp_write - stamp_count) + capacity;
        s32 i;

        for (i = 0; i < stamp_count && found == 0; i++) {
            MovieTimeStamp *stamp = &stream->stamps[(read_start + i) % capacity];

            if (((stop + data_size - stamp->pos) % data_size) < stamp->len) {
                found = 1;
            }
        }
    }

    return found;
}

s32 MovieStream_GetStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp_out) {
    u32 ipu_bp = (u32)*IPU_BP;
    u32 ifc_fp_qwc = ((ipu_bp >> MOVIE_IPU_BP_FP_SHIFT) & MOVIE_IPU_BP_FP_MASK) +
                     ((ipu_bp >> MOVIE_IPU_BP_IFC_SHIFT) & MOVIE_IPU_BP_IFC_MASK);
    u32 read_addr = (u32)*D4_MADR - (ifc_fp_qwc * 16);
    s32 bp_byte = (s32)(stream->saved.ipu_bp & MOVIE_IPU_BP_BIT_MASK) >> 3;
    s32 data_size = stream->block_count << MOVIE_STREAM_BLOCK_SHIFT;
    u32 cur_pos;
    s32 stamp_count;

    WaitSema(stream->sema);
    stamp_out->pts = -1;
    stamp_out->dts = -1;

    cur_pos = (read_addr + (u32)bp_byte + (u32)data_size - (u32)(uintptr_t)stream->data) % (u32)data_size;
    stamp_count = stream->stamp_count;
    if (stamp_count > 0) {
        s32 capacity = stream->stamp_capacity;
        s32 read_start = (stream->stamp_write - stamp_count) + capacity;
        s32 found = 0;
        s32 expired = 0;
        s32 i;

        for (i = 0; i < stamp_count && found == 0; i++) {
            MovieTimeStamp *stamp = &stream->stamps[(read_start + i) % capacity];

            if ((((s32)cur_pos + data_size - stamp->pos) % data_size) < stamp->len) {
                found = 1;
                if (stamp->pts >= 0) {
                    stamp_out->pts = stamp->pts;
                    stamp_out->dts = stamp->dts;
                    stamp->pts = -1;
                    stamp->dts = -1;
                }
            } else {
                expired += 1;
            }
        }

        if (expired > stamp_count) {
            expired = stamp_count;
        }
        stream->stamp_count = stamp_count - expired;
    }

    SignalSema(stream->sema);
    return 1;
}

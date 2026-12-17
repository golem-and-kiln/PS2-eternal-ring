/* Movie DMA streaming, field packet assembly, and timestamp lookup helpers. */
#ifndef ER_GFX_MOVIE_STREAM_DMA_PACKETS_H
#define ER_GFX_MOVIE_STREAM_DMA_PACKETS_H

#include "common.h"
#include "gfx/movie.h"

#define MOVIE_IPU_BP_BIT_MASK 0x7F
#define MOVIE_IPU_BP_IFC_SHIFT 8
#define MOVIE_IPU_BP_IFC_MASK 0xF
#define MOVIE_IPU_BP_FP_SHIFT 16
#define MOVIE_IPU_BP_FP_MASK 0x3

#define MOVIE_DMA_TAG_ID_END 0
#define MOVIE_DMA_TAG_ID_CNT 1
#define MOVIE_DMA_TAG_ID_REF 3
#define MOVIE_DMA_TAG_ID_SHIFT 28

#define MOVIE_STREAM_BLOCK_SIZE 0x800
#define MOVIE_STREAM_BLOCK_SHIFT 11
#define MOVIE_STREAM_BLOCK_QWC 0x80

#endif

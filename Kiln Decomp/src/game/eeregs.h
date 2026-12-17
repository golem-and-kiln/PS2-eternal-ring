/*
 * EE memory-mapped I/O and scratchpad definitions for Eternal Ring (SLUS-20015).
 * Derived from the public PlayStation 2 Emotion Engine hardware map.
 */
#ifndef ER_EEREGS_H
#define ER_EEREGS_H

#include "common.h"

/* Scratchpad RAM (16 KB at 0x70000000..0x70003FFF). */
#define EE_SPR_BASE 0x70000000
#define SPR(type, off) ((volatile type *)(EE_SPR_BASE + (off)))

/* Timers. */
#define T0_COUNT ((volatile s32 *)0x10000000)
#define T0_MODE ((volatile s32 *)0x10000010)
#define TIMER_MODE_EQUF 0x400
#define T1_COUNT ((volatile s32 *)0x10000800)
#define T1_MODE ((volatile s32 *)0x10000810)
#define T3_MODE ((volatile s32 *)0x10001810)

/* IPU. */
#define IPU_CMD ((volatile s32 *)0x10002000)
#define IPU_CTRL ((volatile s32 *)0x10002010)
#define IPU_CTRL_OFC_MASK 0xF0
#define IPU_BP ((volatile s32 *)0x10002020)
#define IPU_TOP ((volatile s32 *)0x10002030)
#define IPU_in_FIFO ((volatile void *)0x10007010)

/* GIF. */
#define GIF_CTRL ((volatile s32 *)0x10003000)
#define GIF_STAT ((volatile s32 *)0x10003020)
#define GIF_STAT_APATH 0xC00

/* VIF0 / VIF1. */
#define VIF0_FBRST ((volatile s32 *)0x10003810)
#define VIF0_ERR ((volatile s32 *)0x10003820)
#define VIF0_MARK ((volatile s32 *)0x10003830)
#define VIF0_FIFO ((volatile void *)0x10004000)
#define VIF1_STAT ((volatile s32 *)0x10003C00)
#define VIF1_FBRST ((volatile s32 *)0x10003C10)
#define VIF1_FIFO ((volatile void *)0x10005000)

/* DMA channels 0..9. */
#define D0_CHCR ((volatile s32 *)0x10008000)
#define D1_CHCR ((volatile s32 *)0x10009000)
#define D1_MADR ((volatile s32 *)0x10009010)
#define D1_QWC ((volatile s32 *)0x10009020)
#define D1_TADR ((volatile s32 *)0x10009030)
#define D2_CHCR ((volatile s32 *)0x1000A000)
#define D2_MADR ((volatile s32 *)0x1000A010)
#define D2_QWC ((volatile s32 *)0x1000A020)
#define D2_TADR ((volatile s32 *)0x1000A030)
#define D3_CHCR ((volatile s32 *)0x1000B000)
#define D3_MADR ((volatile s32 *)0x1000B010)
#define D3_QWC ((volatile s32 *)0x1000B020)
#define D4_CHCR ((volatile s32 *)0x1000B400)
#define D4_MADR ((volatile s32 *)0x1000B410)
#define D4_QWC ((volatile s32 *)0x1000B420)
#define D4_TADR ((volatile s32 *)0x1000B430)
#define D5_CHCR ((volatile s32 *)0x1000C000)
#define D6_CHCR ((volatile s32 *)0x1000C400)
#define D7_CHCR ((volatile s32 *)0x1000C800)
#define D8_CHCR ((volatile s32 *)0x1000D000)
#define D8_MADR ((volatile s32 *)0x1000D010)
#define D8_QWC ((volatile s32 *)0x1000D020)
#define D8_SADR ((volatile s32 *)0x1000D080)
#define D9_CHCR ((volatile s32 *)0x1000D400)
#define D9_MADR ((volatile s32 *)0x1000D410)
#define D9_QWC ((volatile s32 *)0x1000D420)
#define D9_TADR ((volatile s32 *)0x1000D430)
#define D9_SADR ((volatile s32 *)0x1000D480)

#define D_CHCR_DIR_FROM_MEMORY 0x1
#define D_CHCR_MOD_CHAIN 0x4
#define D_CHCR_TTE 0x40
#define D_CHCR_STR 0x100
#define D_MADR_SPR 0x80000000
#define D_CHCR_TAG_ID_BITS 0xF0000000

#define DMA_TAG_ID_MASK 0x70000000
#define DMA_TAG_ID_CNT 0x10000000
#define DMA_TAG_ID_REF 0x30000000
#define DMA_TAG_ID_END 0x70000000

#define EE_UNCACHED_ALIAS 0x20000000
#define EE_UNCACHED_ACCELERATED_ALIAS 0x30000000
#define EE_PHYSICAL_ADDRESS_MASK 0x0FFFFFFF

/* DMA controller & INTC. */
#define D_CTRL ((volatile s32 *)0x1000E000)
#define D_CTRL_DMAE 0x1
#define D_CTRL_RELE 0x2
#define D_STAT ((volatile s32 *)0x1000E010)
#define D_PCR ((volatile s32 *)0x1000E020)
#define D_SQWC ((volatile s32 *)0x1000E030)
#define D_RBSR ((volatile s32 *)0x1000E040)
#define D_RBOR ((volatile s32 *)0x1000E050)
#define D_STADR ((volatile s32 *)0x1000E060)
#define D_ENABLER ((volatile s32 *)0x1000F520)
#define D_ENABLEW ((volatile s32 *)0x1000F590)
#define D_ENABLE_HOLD 0x10000
#define INTC_STAT ((volatile s32 *)0x1000F000)

/* GS privileged registers (64-bit). */
#define GS_PMODE ((volatile s64 *)0x12000000)
#define GS_SMODE2 ((volatile s64 *)0x12000020)
#define GS_DISPFB1 ((volatile s64 *)0x12000070)
#define GS_DISPLAY1 ((volatile s64 *)0x12000080)
#define GS_DISPFB2 ((volatile s64 *)0x12000090)
#define GS_DISPLAY2 ((volatile s64 *)0x120000A0)
#define GS_EXTDATA ((volatile s64 *)0x120000C0)
#define GS_BGCOLOR ((volatile s64 *)0x120000E0)
#define GS_CSR ((volatile u64 *)0x12001000)
#define GS_BUSDIR ((volatile u64 *)0x12001040)
#define GS_CSR_FINISH 0x2
#define GS_CSR_FIELD 0x2000
#define GS_CSR_FIELD_SHIFT 13

#endif /* ER_EEREGS_H */

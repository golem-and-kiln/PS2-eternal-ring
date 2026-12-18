/* Low-level GIF, DMA tag, and GS register packet builders for the movie display pipeline. */
#include "gfx/movie.h"
#include "gfx/gs.h"
#include <stdint.h>

int GsPacket_AddTexturedSprite(int packet, s32 *screen_rect, s32 *texture_rect) {
    return GsPacket_AddXyz2(
        GsPacket_AddUv(
            GsPacket_AddXyz2(GsPacket_AddUv(GsPacket_AddPrim(packet, 6, 0, 1, 0, 0, 0, 1, 0, 0), texture_rect[0],
                                            texture_rect[1]),
                             screen_rect[0], screen_rect[1], 0),
            texture_rect[0] + texture_rect[2], texture_rect[1] + texture_rect[3]),
        screen_rect[0] + screen_rect[2], screen_rect[1] + screen_rect[3], 0);
}

int GsPacket_AddColorSprite(int packet, s32 *rect, u32 color) {
    return GsPacket_AddXyz2(
        GsPacket_AddRgbaq(GsPacket_AddXyz2(GsPacket_AddPrim(packet, 6, 0, 0, 0, 0, 0, 1, 0, 0), rect[0], rect[1], 0),
                          color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24, 0),
        rect[0] + rect[2], rect[1] + rect[3], 0);
}

int GsPacket_AddDmaTag(int packet, u32 spr, u32 addr, u32 irq, u32 tag_id, u32 pce, u32 qwc) {
    u64 *tag = (u64 *)(uintptr_t)packet;

    *tag = ((u64)spr << 63) | ((u64)(addr & ~0xF) << 32) | ((u64)irq << 31) | ((u64)tag_id << 28) | ((u64)pce << 26) | qwc;
    return (int)(uintptr_t)(tag + 2);
}

int GsPacket_AddGifTag(int packet, s64 regs, s32 nreg, s32 flg, s32 prim, s32 pre, s32 eop, s32 nloop) {
    u32 *words = (u32 *)(uintptr_t)packet;

    words[0] = (eop << 15) | nloop;
    words[1] = (pre << 14) | (prim << 15) | (flg << 26) | (nreg << 28);
    words[2] = regs & 0xFFFFFFFF;
    words[3] = regs >> 32;
    return (int)(uintptr_t)(words + 4);
}

int GsPacket_AddReg(int packet, s32 reg, s64 value) {
    u32 *words = (u32 *)(uintptr_t)packet;

    words[0] = value & 0xFFFFFFFF;
    words[1] = value >> 32;
    words[2] = reg;
    words[3] = 0;
    return (int)(uintptr_t)(words + 4);
}

int GsPacket_AddTexflush(int packet) {
    return GsPacket_AddReg(packet, GS_REG_TEXFLUSH, 0);
}

int GsPacket_AddTex1(s64 packet, u32 lcm, u32 mxl, u32 mmag, u32 mmin, u32 mtba, u32 lod_l, u64 lod_k) {
    u64 low = ((u64)lcm) | (lod_k << 32);
    u64 middle = (((u64)mxl) << 2) | (((u64)mtba) << 9);
    u64 high = ((((u64)mmin) << 6) | (((u64)mmag) << 5)) | (((u64)lod_l) << 19);

    return GsPacket_AddReg((int)packet, GS_REG_TEX1_1, (s64)((low | middle) | high));
}

int GsPacket_AddTex0(s64 packet, u32 tbp0, u32 tbw, u32 psm, u32 tex_width_log2, u32 tex_height_log2,
                     u32 tcc, u32 tfx, u32 cbp, u32 cpsm, u32 csm, u32 csa, u32 cld) {
    u64 value;

    value = tbp0 | ((u64)tbw << 14) | ((u64)psm << 20) | ((u64)tex_width_log2 << 26) |
            ((u64)tex_height_log2 << 30) | ((u64)tcc << 34) | ((u64)tfx << 35) |
            ((u64)cbp << 37) | ((u64)cpsm << 51) | ((u64)csm << 55) | ((u64)csa << 56) | ((u64)cld << 61);
    return GsPacket_AddReg((int)packet, GS_REG_TEX0_1, (s64)value);
}

int GsPacket_AddPrim(int packet, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return GsPacket_AddReg(packet, GS_REG_PRIM,
                           prim | ((u64)iip << 3) | ((u64)tme << 4) | ((u64)fge << 5) | ((u64)abe << 6) |
                               ((u64)aa1 << 7) | ((u64)fst << 8) | ((u64)ctxt << 9) | ((u64)fix << 10));
}

int GsPacket_AddUv(int packet, u32 tex_u, u32 tex_v) {
    return GsPacket_AddReg(packet, GS_REG_UV, tex_u | ((u64)tex_v << 16));
}

int GsPacket_AddRgbaq(s64 packet, u32 red, u32 green, u32 blue, u32 alpha, u64 q_value) {
    u64 low = ((u64)blue << 16) | ((u64)green << 8);
    u64 high = red | (q_value << 32);

    return GsPacket_AddReg((int)packet, GS_REG_RGBAQ, (s64)(high | low | ((u64)alpha << 24)));
}

int GsPacket_AddXyz2(int packet, u32 pos_x, u32 pos_y, u32 depth) {
    return GsPacket_AddReg(packet, GS_REG_XYZ2, pos_x | ((u64)pos_y << 16) | ((u64)depth << 32));
}

int GsPacket_AddFrame(s64 packet, u32 fbp, u32 fbw, u32 psm, u64 fbmsk) {
    u64 low = fbp | (fbmsk << 32);
    u64 high = ((u64)psm << 24) | ((u64)fbw << 16);

    return GsPacket_AddReg((int)packet, GS_REG_FRAME_1, (s64)(low | high));
}

int GsPacket_AddTest(int packet, u32 ate, u32 atst, u32 aref, u32 afail, u32 date, u32 datm, u32 zte, u32 ztst) {
    return GsPacket_AddReg(packet, GS_REG_TEST_1,
                           ate | ((u64)atst << 1) | ((u64)aref << 4) | ((u64)afail << 12) | ((u64)date << 14) |
                               ((u64)datm << 15) | ((u64)zte << 16) | ((u64)ztst << 17));
}

int GsPacket_AddScissor(s64 packet, u32 scax0, u32 scax1, u32 scay0, u64 scay1) {
    u64 low = scax0 | (scay1 << 48);
    u64 high = ((u64)scay0 << 32) | ((u64)scax1 << 16);

    return GsPacket_AddReg((int)packet, GS_REG_SCISSOR_1, (s64)(low | high));
}

int GsPacket_AddXyOffset(int packet, u32 offset_x, u32 offset_y) {
    return GsPacket_AddReg(packet, GS_REG_XYOFFSET_1, offset_x | ((u64)offset_y << 32));
}

int GsPacket_AddPrmodecont(int packet, u32 use_prim) {
    return GsPacket_AddReg(packet, GS_REG_PRMODECONT, (u64)use_prim);
}

int GsPacket_AddPrmode(int packet, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix) {
    return GsPacket_AddReg(packet, GS_REG_PRMODE,
                           ((u64)iip << 3) | ((u64)tme << 4) | ((u64)fge << 5) | ((u64)abe << 6) |
                               ((u64)aa1 << 7) | ((u64)fst << 8) | ((u64)ctxt << 9) | ((u64)fix << 10));
}

int GsPacket_AddClamp(s64 packet, u64 wms, u64 wmt, u64 minu, u64 maxu, u64 minv, u64 maxv) {
    u64 low = ((wms << 32) >> 32) | (maxv << 34);
    u64 middle = ((maxu << 32) >> 18) | ((minu << 32) >> 28);
    u64 high = ((wmt << 32) >> 30) | ((minv << 32) >> 8);

    return GsPacket_AddReg((int)packet, GS_REG_CLAMP_1, (s64)(low | middle | high));
}

int GsPacket_AddBitbltbuf(int packet, u32 dest_base, u32 dest_width, u32 dest_format) {
    return GsPacket_AddReg(packet, GS_REG_BITBLTBUF,
                           ((u64)dest_format << 56) | ((u64)dest_width << 48) | ((u64)dest_base << 32));
}

int GsPacket_AddTrxpos(int packet, u32 direction, u32 dest_x, u32 dest_y) {
    return GsPacket_AddReg(packet, GS_REG_TRXPOS,
                           ((u64)direction << 59) | ((u64)dest_y << 48) | ((u64)dest_x << 32));
}

int GsPacket_AddTrxreg(int packet, u32 width, u32 height) {
    return GsPacket_AddReg(packet, GS_REG_TRXREG, ((u64)height << 32) | width);
}

int GsPacket_AddTrxdir(int packet, u32 direction) {
    return GsPacket_AddReg(packet, GS_REG_TRXDIR, (u64)direction);
}

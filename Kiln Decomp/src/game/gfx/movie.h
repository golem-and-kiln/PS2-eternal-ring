/* Movie player state structures and modular internal interfaces (MPEG/IPU/SPU2 playback). */
#ifndef ER_GFX_MOVIE_H
#define ER_GFX_MOVIE_H

#include "common.h"
#include <libmpeg.h>

typedef struct {
    int state;
    u8 header[0x28];
    int header_count;
    u8 *data;
    int put;
    int count;
    int size;
    int total_bytes;
    int iop_buffer;
    int iop_buffer_size;
    int iop_last_pos;
    int total_bytes_sent;
} MovieAudio;

#define MOVIE_AUDIO_STATE_INIT 0
#define MOVIE_AUDIO_STATE_PRESET 1
#define MOVIE_AUDIO_STATE_PLAY 2
#define MOVIE_AUDIO_STATE_PAUSE 3

typedef struct {
    u8 bytes[4];
} MovieEndCode;

typedef struct {
    u8 data[0x50000];
    int put;
    int count;
    int size;
} MovieReadBuffer;

typedef struct {
    u64 tag;
    u64 pad08;
} MovieDmaTag;

typedef struct {
    s32 is_cd_stream;
    s32 size;
    u32 lsn;
    u32 cd_size;
    char pad10[0x1C];
    s32 iop_buffer;
    s32 file_fd;
} MovieFile;

typedef struct {
    s64 pmode;
    s64 smode2;
    s32 dispfb_lo;
    s32 dispfb_hi;
    s64 display;
    s64 bgcolor;
    s32 frame_base[2];
    s32 screen_x;
    s32 screen_y;
    s32 width;
    s32 height;
    s32 picture_width;
    s32 picture_height;
} MovieDisplay;

typedef struct {
    u8 pixels[0x118000];
} MovieOutPicture;

typedef struct {
    s32 status;
    char pad04[0x3C];
    u8 field_packets[5][0x1AB00];
} MovieOutTag;

#define MOVIE_OUT_STATUS_EMPTY 0
#define MOVIE_OUT_STATUS_SHOWN_EVEN 1
#define MOVIE_OUT_STATUS_FULL 2

typedef struct {
    MovieOutPicture *data;
    MovieOutTag *tag;
    volatile s32 write;
    volatile s32 count;
    s32 size;
} MovieOutBuffer;

typedef struct {
    s64 pts;
    s64 dts;
    s32 pos;
    s32 len;
} MovieTimeStamp;

typedef struct {
    u32 d4_madr;
    u32 d4_tadr;
    u32 d4_qwc;
    u32 d4_chcr;
    u32 d3_madr;
    u32 d3_qwc;
    u32 d3_chcr;
    u32 ipu_bp;
    u32 ipu_ctrl;
} MovieDmaRegisters;

typedef struct {
    u8 *data;
    void *tags;
    s32 block_count;
    s32 dma_start;
    s32 dma_count;
    s32 read_bytes;
    s32 data_size;
    MovieDmaRegisters saved;
    s32 sema;
    s32 is_active;
    s64 total_bytes;
    MovieTimeStamp *stamps;
    s32 stamp_capacity;
    s32 stamp_count;
    s32 stamp_write;
} MovieStreamBuffer;

#define MOVIE_STREAM_DATA_ADDRESS(stream) (*(s32 *)&(stream)->data)

typedef struct {
    sceMpeg mpeg;
    MovieStreamBuffer stream;
    s32 state;
    s32 pad_AC;
    s32 dmac_handler;
    s32 intc_handler;
} MovieVideoDecoder;

#define MOVIE_VIDEO_STATE_RUNNING 0
#define MOVIE_VIDEO_STATE_ABORT 1
#define MOVIE_VIDEO_STATE_FLUSHED 2
#define MOVIE_VIDEO_STATE_ENDED 3

typedef struct {
    s32 type;
    char *err_message;
} MovieErrorCallbackData;

typedef struct {
    s32 type;
    s64 pts;
    s64 dts;
} MovieStampCallbackData;

typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    u32 len;
    s64 pts;
    s64 dts;
} MovieStreamCallbackData;

extern MovieOutBuffer movie_out_buffer;
extern MovieDisplay movie_display;
extern MovieVideoDecoder movie_decoder;
extern MovieAudio movie_audio;
extern s32 movie_idle_vblanks;
extern volatile s32 movie_pictures_enabled;
extern volatile s32 movie_picture_vblanks;
extern volatile s32 movie_picture_shown;
extern volatile s32 movie_start_field;
extern volatile s32 movie_path3_busy;

void Movie_Yield(void);
void Movie_DebugPrint(char *message);
int MovieAudio_Init(MovieAudio *audio, u8 *data, int size, int iop_buffer_size);
void MovieAudio_Reset(MovieAudio *audio);
int MovieAudio_Delete(MovieAudio *audio);
void MovieAudio_BeginPut(MovieAudio *audio, u8 **first, int *first_size, u8 **second, int *second_size);
void MovieAudio_EndPut(MovieAudio *audio, int size);
s32 MovieAudio_IsPreset(MovieAudio *audio);
void MovieAudio_Start(MovieAudio *audio);
int MovieAudio_SendToIop(MovieAudio *audio);
void MovieAudio_GetIopSpace(int *first, int *first_size, int *second, int *second_size, MovieAudio *audio,
                            int play_pos);
int MovieAudio_SendTwoAreas(u8 *first_dest, int first_dest_size, u8 *second_dest, int second_dest_size,
                            u8 *first_src, int first_src_size, u8 *second_src, int second_src_size);
int Movie_SendToIop(void *dest, void *src, int size);

void MovieDisplay_Init(MovieDisplay *display, s32 screen_x, s32 screen_y, s32 width, s32 height,
                       s32 picture_width, s32 picture_height);
void MovieDisplay_Delete(MovieDisplay *display);
void MovieDisplay_BuildFieldPackets(MovieDisplay *display, u32 packet_start, u32 picture, s32 field);
void MovieDisplay_ShowField(MovieDisplay *display, s32 second);
void MovieDisplay_Clear(MovieDisplay *display, u32 color);

int GsPacket_AddTexturedSprite(int packet, s32 *screen_rect, s32 *texture_rect);
int GsPacket_AddColorSprite(int packet, s32 *rect, u32 color);
void Movie_SendGifChain(u32 chain);
int Movie_VblankHandler(int cause);
int Movie_GifDmaHandler(int channel);
void Movie_StartDisplay(s32 field);
void Movie_StopDisplay(void);
int Movie_VideoCallback(sceMpeg *mpeg, MovieStreamCallbackData *stream_data, MovieReadBuffer *read_buffer);
int Movie_AudioCallback(sceMpeg *mpeg, MovieStreamCallbackData *stream_data, MovieReadBuffer *read_buffer);
int Movie_CopyTwoAreas(u8 *first_dest, int first_dest_size, u8 *second_dest, int second_dest_size,
                       u8 *first_src, int first_src_size, u8 *second_src, int second_src_size);
void Movie_LoadModule(const char *path);
int Movie_OpenFileWithSize(char *path, int *size);

int GsPacket_AddDmaTag(int packet, u32 spr, u32 addr, u32 irq, u32 tag_id, u32 pce, u32 qwc);
int GsPacket_AddGifTag(int packet, s64 regs, s32 nreg, s32 flg, s32 prim, s32 pre, s32 eop, s32 nloop);
int GsPacket_AddReg(int packet, s32 reg, s64 value);
int GsPacket_AddTexflush(int packet);
int GsPacket_AddTex1(s64 packet, u32 lcm, u32 mxl, u32 mmag, u32 mmin, u32 mtba, u32 lod_l, u64 lod_k);
int GsPacket_AddTex0(s64 packet, u32 tbp0, u32 tbw, u32 psm, u32 tex_width_log2, u32 tex_height_log2,
                     u32 tcc, u32 tfx, u32 cbp, u32 cpsm, u32 csm, u32 csa, u32 cld);
int GsPacket_AddPrim(int packet, u32 prim, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix);
int GsPacket_AddUv(int packet, u32 tex_u, u32 tex_v);
int GsPacket_AddRgbaq(s64 packet, u32 red, u32 green, u32 blue, u32 alpha, u64 q_value);
int GsPacket_AddXyz2(int packet, u32 pos_x, u32 pos_y, u32 depth);
int GsPacket_AddFrame(s64 packet, u32 fbp, u32 fbw, u32 psm, u64 fbmsk);
int GsPacket_AddTest(int packet, u32 ate, u32 atst, u32 aref, u32 afail, u32 date, u32 datm, u32 zte, u32 ztst);
typedef int (*GsPacketScissor32Fn)(s32, u32, u32, u32, u32);
#define GS_PACKET_ADD_SCISSOR_32(packet, x0, x1, y0, y1) \
    ((GsPacketScissor32Fn)GsPacket_AddScissor)(packet, x0, x1, y0, y1)

int GsPacket_AddScissor(s64 packet, u32 scax0, u32 scax1, u32 scay0, u64 scay1);
int GsPacket_AddXyOffset(int packet, u32 offset_x, u32 offset_y);
int GsPacket_AddPrmodecont(int packet, u32 use_prim);
int GsPacket_AddPrmode(int packet, u32 iip, u32 tme, u32 fge, u32 abe, u32 aa1, u32 fst, u32 ctxt, u32 fix);
int GsPacket_AddClamp(s64 packet, u64 wms, u64 wmt, u64 minu, u64 maxu, u64 minv, u64 maxv);
int GsPacket_AddBitbltbuf(int packet, u32 dest_base, u32 dest_width, u32 dest_format);
int GsPacket_AddTrxpos(int packet, u32 direction, u32 dest_x, u32 dest_y);
int GsPacket_AddTrxreg(int packet, u32 width, u32 height);
int GsPacket_AddTrxdir(int packet, u32 direction);

void MovieReadBuf_Init(MovieReadBuffer *buffer);
void MovieReadBuf_Delete(MovieReadBuffer *buffer);
int MovieReadBuf_BeginPut(MovieReadBuffer *buffer, u8 **dest);
int MovieReadBuf_EndPut(MovieReadBuffer *buffer, int size);
int MovieReadBuf_BeginGet(MovieReadBuffer *buffer, u8 **src);
int MovieReadBuf_EndGet(MovieReadBuffer *buffer, int size);

void MovieOut_Init(MovieOutBuffer *buffer, MovieOutPicture *data, MovieOutTag *tag, s32 size);
void MovieOut_Delete(MovieOutBuffer *buffer);
void MovieOut_Reset(MovieOutBuffer *buffer);
s32 MovieOut_IsFull(MovieOutBuffer *buffer);
void MovieOut_Commit(MovieOutBuffer *buffer);
MovieOutPicture *MovieOut_GetWriteSlot(MovieOutBuffer *buffer);
s32 MovieOut_IsEmpty(MovieOutBuffer *buffer);
MovieOutTag *MovieOut_GetOldestTag(MovieOutBuffer *buffer);
void MovieOut_DropOldest(MovieOutBuffer *buffer);

int MovieStream_GetBlockIndex(MovieStreamBuffer *stream, u32 address);
void Movie_SetD3Chcr(int chcr);
void Movie_SetD4Chcr(int chcr);
void Movie_SetDmaTag(MovieDmaTag *dma_tag, u32 address, u32 tag_id, u32 qwc);
int MovieStream_Init(MovieStreamBuffer *stream, u8 *data, MovieDmaTag *tags, int block_count,
                     MovieTimeStamp *stamps, int stamp_capacity);
int MovieStream_Reset(MovieStreamBuffer *stream);
void MovieStream_BeginPut(MovieStreamBuffer *stream, u8 **first, int *first_size, u8 **second,
                          int *second_size);
void MovieStream_EndPut(MovieStreamBuffer *stream, int size);
int MovieStream_AddDma(MovieStreamBuffer *stream);
int MovieStream_StopDma(MovieStreamBuffer *stream);
int MovieStream_RestartDma(MovieStreamBuffer *stream);
int MovieStream_Delete(MovieStreamBuffer *stream);
int MovieStream_IsActive(MovieStreamBuffer *stream);
int MovieStream_GetCount(MovieStreamBuffer *stream);
void MovieStream_Flush(MovieStreamBuffer *stream);
int MovieStream_IsStampAt(MovieStreamBuffer *stream, s32 stop);
int MovieStream_TrimStamps(MovieStreamBuffer *stream, MovieTimeStamp *new_stamp);
int MovieStream_PutStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp);
int MovieStream_GetStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp_out);

int MovieVideo_Init(MovieVideoDecoder *decoder, u8 *work_area, int work_area_size, u8 *data,
                    MovieDmaTag *tags, int block_count, MovieTimeStamp *stamps, int stamp_capacity);
void MovieVideo_SetDecodeMode(MovieVideoDecoder *decoder, int intra, int predicted, int bidirectional);
int MovieVideo_SetStream(MovieVideoDecoder *decoder, int type, int channel, sceMpegCallback callback,
                         void *data);
void MovieVideo_BeginPut(MovieVideoDecoder *decoder, u8 **first, s32 *first_size, u8 **second,
                         s32 *second_size);
void MovieVideo_EndPut(MovieVideoDecoder *decoder, s32 size);
void MovieVideo_ResetState(MovieVideoDecoder *decoder);
int MovieVideo_Delete(MovieVideoDecoder *decoder);
void MovieVideo_Abort(MovieVideoDecoder *decoder);
int MovieVideo_GetState(MovieVideoDecoder *decoder);
s32 MovieVideo_SetState(MovieVideoDecoder *decoder, s32 state);
int MovieVideo_PutStamp(MovieVideoDecoder *decoder, s64 pts, s64 dts, u8 *start, s32 len);
int MovieVideo_GetInputCount(MovieVideoDecoder *decoder);
int MovieVideo_GetInputSpace(MovieVideoDecoder *decoder);
int MovieVideo_Flush(MovieVideoDecoder *decoder);
int MovieVideo_IsFlushed(MovieVideoDecoder *decoder);
void MovieVideo_Main(void *decoder_argument);
int MovieVideo_DecodeAll(MovieVideoDecoder *decoder);
int Movie_OnMpegError(sceMpeg *mpeg, void *callback_data, void *user_data);
int Movie_OnMpegNoData(sceMpeg *mpeg, void *callback_data, void *user_data);
int Movie_OnMpegStopDma(sceMpeg *mpeg, void *callback_data, void *user_data);
int Movie_OnMpegRestartDma(sceMpeg *mpeg, void *callback_data, void *user_data);
int Movie_OnMpegBackground(sceMpeg *mpeg, void *callback_data, void *user_data);
int Movie_OnMpegTimeStamp(sceMpeg *mpeg, MovieStampCallbackData *callback_data, void *user_data);
int MovieVideo_CopyTwoAreas(u8 *dest0, s32 dest0_size, u8 *dest1, s32 dest1_size, u8 *source0,
                            s32 source0_size, u8 *source1, s32 source1_size);
void Movie_PumpAudio(void);

extern char movie_empty_arg[];

#endif

/* Debug 4-bit font upload and overlay text log (TextLog_LoadFont..TextLog_SetColor). */
#ifndef ER_DEBUG_TEXT_LOG_H
#define ER_DEBUG_TEXT_LOG_H

#include "common.h"
#include <stdarg.h>

typedef struct {
    int tex_u;
    int tex_v;
    char pad08[0x08];
    int red;
    int green;
    int blue;
    int alpha;
    int pos_x;
    int pos_y;
    int pos_z;
    char pad2C[0x04];
} TextLogVertex;

typedef struct {
    TextLogVertex corners[2];
} TextLogGlyph;

typedef struct {
    int tag[4];
    TextLogGlyph glyphs[37];
} TextLogPacket;

typedef struct {
    TextLogGlyph *packet;
    char pad04[0x0C];
    int left;
    int top;
    int width;
    int height;
    int depth;
    char pad24[0x0C];
    int red;
    int green;
    int blue;
    char pad3C[0x04];
    int font_base;
    int palette_base;
    int font_buffer_width;
    int used;
    char text[0x800];
} TextLog;

extern char text_log_font_palette[0x40];
extern char text_log_font[0x4000];

void TextLog_LoadFont(int font_base, int palette_base);
void TextLog_SetWindow(int window_x, int window_y, int width, int height, int offset_x, int offset_y,
                       int screen_width, int screen_height, int depth);
void TextLog_PutChar(char character, int pos_x, int pos_y, int pos_z);
void TextLog_SendGsRegs(void);
void TextLog_AppendV(char *format, va_list args);
void TextLog_Printf(char *format, ...);
void TextLog_Flush(void);
void TextLog_SetColor(int *color);

#endif

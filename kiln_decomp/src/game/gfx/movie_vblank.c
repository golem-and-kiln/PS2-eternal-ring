/* Movie vblank / GIF DMA handlers and display enable toggles. */
#include "gfx/movie.h"
#include <eeregs.h>
#include <libgraph.h>
#include <stdint.h>

void Movie_SendGifChain(u32 chain) {
    *D2_TADR = chain & EE_PHYSICAL_ADDRESS_MASK;
    *D2_CHCR = D_CHCR_STR | D_CHCR_DIR_FROM_MEMORY | D_CHCR_MOD_CHAIN;
}

int Movie_VblankHandler(int cause) {
    MovieOutTag *tag;

    (void)cause;

    movie_start_field = (*GS_CSR >> GS_CSR_FIELD_SHIFT) & 1;
    if (movie_pictures_enabled != 0) {
        movie_picture_vblanks++;
        movie_path3_busy = sceGsSyncPath(1, 0);
        if (movie_path3_busy == 0) {
            tag = MovieOut_GetOldestTag(&movie_out_buffer);
            if (tag == NULL) {
                movie_idle_vblanks++;
                return 0;
            }
            if (movie_start_field == 0 && tag->status == MOVIE_OUT_STATUS_FULL) {
                MovieDisplay_ShowField(&movie_display, 0);
                Movie_SendGifChain((u32)(uintptr_t)tag->field_packets[1]);
                tag->status = MOVIE_OUT_STATUS_SHOWN_EVEN;
            } else if (movie_start_field != 0 && tag->status == MOVIE_OUT_STATUS_SHOWN_EVEN) {
                MovieDisplay_ShowField(&movie_display, 1);
                Movie_SendGifChain((u32)(uintptr_t)tag->field_packets[0]);
                tag->status = MOVIE_OUT_STATUS_EMPTY;
                movie_picture_shown = 1;
            }
        }
    }
    return 0;
}

int Movie_GifDmaHandler(int channel) {
    (void)channel;
    if (movie_pictures_enabled != 0 && movie_picture_shown != 0) {
        MovieOut_DropOldest(&movie_out_buffer);
        movie_picture_shown = 0;
    }
    return 0;
}

void Movie_StartDisplay(s32 field) {
    while (sceGsSyncV(0) == field) {
    }
    movie_idle_vblanks = 0;
    movie_pictures_enabled = 1;
    movie_picture_vblanks = 0;
}

void Movie_StopDisplay(void) {
    movie_pictures_enabled = 0;
    movie_idle_vblanks = 0;
}

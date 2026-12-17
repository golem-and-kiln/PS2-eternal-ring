/* Movie background audio pump helper (apoll). */
#include "gfx/movie.h"

void Movie_PumpAudio(void) {
    MovieAudio_SendToIop(&movie_audio);
}

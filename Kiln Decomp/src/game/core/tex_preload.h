/* Preload texture chunk table upload helper. */
#ifndef ER_CORE_TEX_PRELOAD_H
#define ER_CORE_TEX_PRELOAD_H

#include "common.h"
#include "core/memory.h"

extern char *tex_preload_cursor;
extern char *tex_preload_limit;

void Texture_PreloadArea(void);

#endif

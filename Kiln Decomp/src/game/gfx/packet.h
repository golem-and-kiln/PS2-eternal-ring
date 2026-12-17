/* GS draw packet structures used by draw environment helpers. */
#ifndef ER_GFX_PACKET_H
#define ER_GFX_PACKET_H

#include "common.h"
#include <libgraph.h>

typedef struct {
    u32 tag[4];
    sceGsDrawEnv env;
} GsDrawPacket;

#endif

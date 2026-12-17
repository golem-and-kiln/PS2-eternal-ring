/* Main-screen GS draw environment switching. */
#include "gfx/draw_env.h"
#include "gfx/packet.h"
#include <eekernel.h>
#include <libgraph.h>

void DrawEnv_PutScreen(void) {
    GsDrawPacket packet;

    packet.tag[0] = 0x8008;
    packet.tag[1] = 0x10000000;
    packet.tag[2] = 0xE;
    packet.tag[3] = 0;
    packet.env = *(context1_buffer_half != 0 ? &game_dbuff.draw0 : &game_dbuff.draw1);
    FlushCache(0);
    sceGsPutDrawEnv(&packet);
}

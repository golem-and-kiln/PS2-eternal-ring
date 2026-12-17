/* Video elementary-stream PTS/DTS timestamp queue insertion (viBufModifyPts..viBufPutTs). */
#include "gfx/movie.h"
#include <eekernel.h>

int MovieStream_TrimStamps(MovieStreamBuffer *stream, MovieTimeStamp *new_stamp) {
    MovieTimeStamp *stamp;
    s32 read = (stream->stamp_write - stream->stamp_count + stream->stamp_capacity) % stream->stamp_capacity;
    s32 data_size = stream->block_count << 11;
    s32 keep_going = TRUE;

    if (stream->stamp_count > 0) {
        while (keep_going) {
            stamp = stream->stamps + read;
            if (stamp->len == 0 || new_stamp->len == 0) {
                break;
            }
            if (MovieStream_IsStampAt(stream, new_stamp->pos)) {
                if (stamp->pts >= 0) {
                    Movie_DebugPrint("pts is not used(a)\n");
                    stamp->pts = -1;
                    stamp->dts = -1;
                    stamp->pos = 0;
                    stamp->len = 0;
                }
                stream->stamp_count = (stream->stamp_count - 1 >= 0) ? stream->stamp_count - 1 : 0;
            } else if ((stamp->pos + data_size - new_stamp->pos) % data_size < new_stamp->len) {
                s32 overlap = new_stamp->pos + new_stamp->len - stamp->pos;

                stamp->pos = new_stamp->pos + new_stamp->len;
                stamp->len -= overlap;
                if (stamp->len == 0) {
                    if (stamp->pts >= 0) {
                        Movie_DebugPrint("pts is not used(b)\n");
                        stamp->pts = -1;
                        stamp->dts = -1;
                        stamp->pos = 0;
                        stamp->len = 0;
                    }
                    stream->stamp_count = (stream->stamp_count - 1 >= 0) ? stream->stamp_count - 1 : 0;
                }
            } else {
                keep_going = FALSE;
            }
            read = (read + 1) % stream->stamp_capacity;
        }
    }
    return 0;
}

int MovieStream_PutStamp(MovieStreamBuffer *stream, MovieTimeStamp *stamp) {
    int is_queued = FALSE;
    MovieTimeStamp *slot;

    WaitSema(stream->sema);
    if (stream->stamp_count < stream->stamp_capacity) {
        MovieStream_TrimStamps(stream, stamp);
        is_queued = TRUE;
        slot = &stream->stamps[stream->stamp_write];
        slot->pos = stamp->pos;
        slot->pts = stamp->pts;
        stream->stamps[stream->stamp_write].len = stamp->len;
        slot->dts = stamp->dts;
        stream->stamp_count++;
        stream->stamp_write = (stream->stamp_write + 1) % stream->stamp_capacity;
    }
    SignalSema(stream->sema);
    return is_queued;
}

/* Target-band step handler dispatcher (0x00139B38 - 0x00139C28). */
#ifndef ER_MODEL_MODEL_W43_H_H
#define ER_MODEL_MODEL_W43_H_H

#include "common.h"

typedef struct ModelW43HCtrl ModelW43HCtrl;

void *model_w43_h_queue_band_step_handler(ModelW43HCtrl *ctrl, void *band0_handler, void *band1_handler,
                                          void *band2_handler, void *band3_handler, void *band4_handler);

#endif

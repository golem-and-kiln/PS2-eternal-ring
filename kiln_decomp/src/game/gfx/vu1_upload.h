/* VU1 microprogram VIF1 DMA uploader. */
#ifndef ER_GFX_VU1_UPLOAD_H
#define ER_GFX_VU1_UPLOAD_H

#include "common.h"

extern u8 vu1_microprogram_0[];
extern u8 vu1_microprogram_1[];
extern u8 vu1_microprogram_2[];
extern u8 vu1_microprogram_3[];

void Vu1_UploadMicroprograms(void);

#endif

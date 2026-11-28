#include "nitro/types.h"

extern void PXI_InitFifo(s32 x, s32 y, const u16 *text, s32 param);

void PXI_Init_020c27d8(s32 x, s32 y, const u16 *text, s32 param)
{
    PXI_InitFifo(x, y, text, param);
}

#include "nitro/types.h"

extern void PXI_InitFifo(u32 value);

void PXI_Init_020baa40(u32 value)
{
    PXI_InitFifo(value);
}

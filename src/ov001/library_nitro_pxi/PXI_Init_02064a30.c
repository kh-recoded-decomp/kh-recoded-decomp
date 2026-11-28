#include "nitro/types.h"

extern u16 PXI_InitFifo(int index);

u16 PXI_Init_02064a30(int index)
{
    return PXI_InitFifo(index);
}

#include "nitro/types.h"

extern void PXI_InitFifo(u16 lockId);

void PXI_Init_020d2e4c(u16 lockId)
{
    PXI_InitFifo(lockId);
}

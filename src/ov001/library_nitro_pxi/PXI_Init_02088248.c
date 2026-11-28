#include "nitro/types.h"

extern void PXI_InitFifo(u32 value);

void PXI_Init_02088248(u32 value)
{
    PXI_InitFifo(value);
}

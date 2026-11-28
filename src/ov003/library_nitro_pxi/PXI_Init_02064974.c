#include "nitro/types.h"

extern BOOL PXI_InitFifo(int container);

BOOL PXI_Init_02064974(int container)
{
    return PXI_InitFifo(container);
}

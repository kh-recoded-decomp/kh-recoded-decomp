#include "nitro/types.h"

extern BOOL PXI_InitFifo(int container);

BOOL PXI_Init_020a8a44(int container)
{
    return PXI_InitFifo(container);
}

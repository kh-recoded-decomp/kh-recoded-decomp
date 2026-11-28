#include "nitro/types.h"

extern int PXI_InitFifo(void *manager, u32 imageKey);

int PXI_Init_020b9078(void *manager, u32 imageKey)
{
    return PXI_InitFifo(manager, imageKey);
}

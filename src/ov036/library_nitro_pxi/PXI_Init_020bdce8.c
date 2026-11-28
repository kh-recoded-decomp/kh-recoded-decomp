#include "nitro/types.h"

extern u32 PXI_InitFifo(void *vm, void *operands);

u32 PXI_Init_020bdce8(void *vm, void *operands)
{
    return PXI_InitFifo(vm, operands);
}

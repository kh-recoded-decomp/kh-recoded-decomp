#include "nitro/types.h"

extern u32 PXI_InitFifo(int pool, u32 key);

u32 PXI_Init_020b9d48(int pool, u32 key)
{
    return PXI_InitFifo(pool, key);
}

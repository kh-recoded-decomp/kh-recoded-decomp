#include "nitro/types.h"

extern u32 PXI_InitFifo(int pool, u32 key, u32 unused, u32 extra);

u32 PXI_Init_020b9d48(int pool, u32 key, u32 unused, u32 extra)
{
    return PXI_InitFifo(pool, key, unused, extra);
}

#include "nitro/types.h"

typedef struct VecFx32 VecFx32;

extern BOOL PXI_InitFifo(VecFx32 *out);

BOOL PXI_Init_020880d8(VecFx32 *out)
{
    return PXI_InitFifo(out);
}

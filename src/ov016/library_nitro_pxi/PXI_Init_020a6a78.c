#include "nitro/types.h"

typedef struct FieldUnit FieldUnit;

extern BOOL PXI_InitFifo(FieldUnit *unit);

BOOL PXI_Init_020a6a78(FieldUnit *unit)
{
    return PXI_InitFifo(unit);
}

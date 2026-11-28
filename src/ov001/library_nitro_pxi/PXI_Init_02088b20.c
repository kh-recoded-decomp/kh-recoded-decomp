#include "nitro/types.h"

extern BOOL PXI_InitFifo(int actorId);

BOOL PXI_Init_02088b20(int actorId)
{
    return PXI_InitFifo(actorId);
}

#include "nitro/types.h"

typedef struct StageEvent StageEvent;

extern void PXI_InitFifo(StageEvent *event, u32 kind);

void PXI_Init_020958dc(StageEvent *event, u32 kind)
{
    PXI_InitFifo(event, kind);
}

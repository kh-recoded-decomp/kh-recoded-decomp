#include "nitro/types.h"

extern void PXI_InitFifo(int x, int y, const u16 *text, int charBase);

void PXI_Init_020c3c18(int x, int y, const u16 *text, int charBase)
{
    PXI_InitFifo(x, y, text, charBase);
}

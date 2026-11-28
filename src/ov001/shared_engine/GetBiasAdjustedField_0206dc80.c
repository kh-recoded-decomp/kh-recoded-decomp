#include "nitro/types.h"

extern u32 GetBoundedEntryField_0206db5c(int index);

u16 GetBiasAdjustedField_0206dc80(int arg0)
{
    u32 base;

    base = GetBoundedEntryField_0206db5c(arg0);
    return (u16)(*(u16 *)(base + 0x94) - 0x8000);
}

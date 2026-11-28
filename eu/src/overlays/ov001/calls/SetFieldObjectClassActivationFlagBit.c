#include "nitro/types.h"

extern u32 GetFieldObjectClassAtIndex(int index);

void
SetFieldObjectClassActivationFlagBit(u32 index, u8 value)
{
    int context = GetFieldObjectClassAtIndex(index);
    *(u8 *)(context + 0x81) = value;
}

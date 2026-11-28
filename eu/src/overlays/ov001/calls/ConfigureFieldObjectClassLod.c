#include "nitro/types.h"

extern u32 GetFieldObjectClassAtIndex(int index);

void
ConfigureFieldObjectClassLod(u32 index, u16 field66, u32 field68, u32 field6c)
{
    int context = GetFieldObjectClassAtIndex(index);
    *(u16 *)(context + 0x66) = field66;
    *(u32 *)(context + 0x68) = field68;
    *(u32 *)(context + 0x6c) = field6c;
}

#include "nitro/types.h"

extern u32 NNSi_FndFreeFromDefaultHeap(int block);

void
FreeFieldObjectShapeStorage(int self)
{
    if (*(int *)(self + 0x18) != 0) {
        NNSi_FndFreeFromDefaultHeap(*(int *)(self + 0x18));
        *(u32 *)(self + 0x18) = 0;
    }
}

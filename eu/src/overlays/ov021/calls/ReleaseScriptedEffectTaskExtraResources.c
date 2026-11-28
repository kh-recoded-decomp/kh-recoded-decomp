#include "nitro/types.h"

extern void NNSi_FndFreeFromDefaultHeap();
extern void ReleaseCallbackOwnedBuffer();
extern void FreeResourceSlots(void *owner, int mode);

void ReleaseScriptedEffectTaskExtraResources(int self, int arg1)
{
    FreeResourceSlots(self, arg1);
    ReleaseCallbackOwnedBuffer(*(u32 *)(self + 0x84));
    NNSi_FndFreeFromDefaultHeap(*(u32 *)(self + 0x84));
}

#include "nitro/types.h"

extern u32 gFieldObjectClassManager;
extern void DestroyListNodes(void);
extern void ReleaseResourceAndDetach(s32 object);
extern void NNSi_FndFreeFromDefaultHeap(void *ptr);
extern void ReleaseEffectResources(void);

void ResetFieldObjectManagerResources(void)
{
    u8 *context;

    context = (u8 *)gFieldObjectClassManager;
    DestroyListNodes();
    *(u32 *)(context + 0x120) = 0;
    if (*(s32 *)(context + 0x11c) != 0) {
        ReleaseResourceAndDetach(*(s32 *)(context + 0x11c));
        NNSi_FndFreeFromDefaultHeap(*(void **)(context + 0x11c));
        *(u32 *)(context + 0x11c) = 0;
    }
    ReleaseEffectResources();
}

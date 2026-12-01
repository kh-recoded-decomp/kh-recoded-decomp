#include "nitro/types.h"

extern u32 g_ov038Context_020bd144;
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);

void FreeOv038ContextSlots_020baf7c(void)
{
    u32 context;
    s32 index;
    void *block;

    context = g_ov038Context_020bd144;
    index = 0;
    do {
        block = *(void **)(context + index * 0x10 + 0x10);
        if (block != 0) {
            NNSi_FndFreeFromDefaultHeap_0202a1c4(block);
        }
        index = index + 1;
    } while (index < 3);
}

#include "nitro/types.h"

extern int gMovieContextState;
extern int NNSi_FndFreeFromDefaultHeap();
extern int FreeBufferAndClearStatus();
extern int RemoveTaggedListEntries();
#if !defined(__MWERKS__)
extern void UpdateStageMarkers(void);
#endif

void FreeSceneGroupObjects(void)
{
    int work;
    int index;
    int group;
    int groupIndex;

    work = *(int *)(gMovieContextState + 0xb8);
#if defined(__MWERKS__)
    RemoveTaggedListEntries(0x20bdb75);
#else
    RemoveTaggedListEntries(UpdateStageMarkers);
#endif
    groupIndex = 0;
    do {
        index = 0;
        group = work + groupIndex * 8;
        if (index < (int)(u32)*(u8 *)(group + 0x318)) {
            do {
                FreeBufferAndClearStatus(*(int *)(group + 0x314) + index * 0x34);
                index = index + 1;
            } while (index < (int)(u32)*(u8 *)(group + 0x318));
        }
        NNSi_FndFreeFromDefaultHeap(*(int *)(group + 0x314));
        groupIndex = groupIndex + 1;
    } while (groupIndex < 4);
}

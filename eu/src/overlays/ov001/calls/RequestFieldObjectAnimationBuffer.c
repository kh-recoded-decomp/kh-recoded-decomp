#include "nitro/types.h"

extern void *ObjectManager_GetSecondEntryParam(int index);
extern void RequestFileLoadFromHeapTail(void *ptr, u32 value);

void RequestFieldObjectAnimationBuffer(u32 param1, u32 value)
{
    void *ptr;

    ptr = ObjectManager_GetSecondEntryParam(param1);
    RequestFileLoadFromHeapTail(ptr, value);
}

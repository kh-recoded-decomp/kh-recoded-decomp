#include "nitro/types.h"

extern void *ObjectManager_GetFirstEntryParam(int index);
extern void AcquireSharedRecord(void *ptr, u32 param2, u32 param3);

u32 RequestFieldObjectModelResource(u32 param1, u32 param2, u32 param3)
{
    void *ptr;

    ptr = ObjectManager_GetFirstEntryParam(param1);
    AcquireSharedRecord(ptr, param2, param3);
    return 1;
}

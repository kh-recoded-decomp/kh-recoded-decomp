#include "nitro/types.h"

extern u32 GetFieldEntryByPoolAndIndex(u32 param1, u32 param2);
extern BOOL DispatchActorCollision();

BOOL DispatchIndexedFieldObjectCollision(u32 unused1, u32 unused2, u32 param3, u32 param4)
{
    u32 context;

    context = GetFieldEntryByPoolAndIndex(unused1, unused2);
    return DispatchActorCollision(context, param3, param4);
}

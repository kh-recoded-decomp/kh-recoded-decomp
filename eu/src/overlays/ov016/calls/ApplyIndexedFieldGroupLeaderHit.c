#include "nitro/types.h"

extern u32 GetFieldEntryByPoolAndIndex(u32 param1, u32 param2);
extern void ApplyGroupLeaderHit();

u32 ApplyIndexedFieldGroupLeaderHit(u32 unused1, u32 unused2, u32 param3)
{
    u32 context;

    context = GetFieldEntryByPoolAndIndex(unused1, unused2);
    ApplyGroupLeaderHit(context, param3);
    return 1;
}

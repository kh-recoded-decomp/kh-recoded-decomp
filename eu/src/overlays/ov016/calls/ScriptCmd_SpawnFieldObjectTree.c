#include "nitro/types.h"

extern u32 ScriptCmd_ReadEntityParams();
extern u32 GetFieldEntryPoolAtIndex(int index);
extern void SpawnFieldObjectTree();

u32 ScriptCmd_SpawnFieldObjectTree(u32 messageId, u32 arg1)
{
    u32 context;
    u32 cursor;
    u8 buffer[92];

    cursor = arg1;
    context = GetFieldEntryPoolAtIndex(ScriptCmd_ReadEntityParams(buffer, messageId, &cursor));
    SpawnFieldObjectTree(context, buffer);
    return 1;
}

#include "nitro/types.h"

extern void UpdateSceneGroupNodes(void *group);
extern void DrawModelSlots(u32 arg);

void UpdateSceneGroupsAndDrawModelSlots(u32 base)
{
    UpdateSceneGroupNodes(base);
    DrawModelSlots(base + 0x18c);
}

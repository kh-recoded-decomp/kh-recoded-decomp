#include "nitro/types.h"

extern void UpdateSceneGroupEntries(void *group, s32 step);
extern void AdvanceModelSlotAnimations(int target, u32 value);

void UpdateSceneGroupAndModelSlotAnimations(int actor, u32 value)
{
    UpdateSceneGroupEntries(actor, value);
    AdvanceModelSlotAnimations(actor + 0x18c, value);
}

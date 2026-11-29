#include "nitro/types.h"
#include "src/overlays/ov041/StageEntryRender.h"

extern int PickTargetInRange(StageEntry *entry, int range);

/* Picks a random opposing entry at most two rows away. */
int PickNearbyTarget(StageEntry *entry)
{
    return PickTargetInRange(entry, 2);
}

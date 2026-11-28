#include "nitro/types.h"

extern void RestartObjectEffect(void *owner);
extern void ClearSessionPackedBit(int eventId);

void ResetSpecialActionState(u32 *actor)
{
    *actor = 0;
    RestartObjectEffect(actor);
    ClearSessionPackedBit(0x3713);
    ClearSessionPackedBit(0x3716);
    ClearSessionPackedBit(0x3717);
}

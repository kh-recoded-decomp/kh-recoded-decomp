#include "nitro/types.h"

extern u32 ActorSlot_IsFlag8SetByIndex();

BOOL GetFieldObjectActorSlotFlag8(int self)
{
    return ActorSlot_IsFlag8SetByIndex(*(u8 *)(self + 0x38));
}

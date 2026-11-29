#include "nitro/types.h"

typedef struct {
    u8 pad_00[0x32];
    u8 value;
} OverlayObject;

extern u32 ActorSlot_IsFlag8SetByIndex(int value);
extern void CacheEntry_SetActive(OverlayObject *obj, u32 value);

void SyncKind7ActorFlagToActiveState(OverlayObject *obj)
{
    u32 result = ActorSlot_IsFlag8SetByIndex((u8)obj->value);
    CacheEntry_SetActive(obj, result);
}

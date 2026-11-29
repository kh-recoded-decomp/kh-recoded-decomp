#include "nitro/types.h"

typedef struct ActorSlot {
    struct ActorSlot *next;
    struct ActorSlot *prev;
    u16 flags;
    u8 pad_0a[6];
    u8 entity[4];
} ActorSlot;

typedef struct {
    u16 unk_00;
    u16 recordCount;
    void **records;
    void *buffer;
    ActorSlot *secondaryHead;
    ActorSlot *secondaryTail;
    ActorSlot *primaryHead;
    ActorSlot *primaryTail;
    ActorSlot *rootHead;
    ActorSlot *slots[0x200];
} ActorRegistry;

#if defined(__MWERKS__)
extern void func_02035998(u16 index);
#define func_02035998Narrow func_02035998
#else
extern void func_02035998(int index);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02035998Narrow(a0) func_02035998((u16)(a0))
#endif
#if defined(__MWERKS__)
extern void ActorSlot_UnlinkByIndex_02035c28(u16 index);
#define ActorSlot_UnlinkByIndex_02035c28Narrow ActorSlot_UnlinkByIndex_02035c28
#else
extern void ActorSlot_UnlinkByIndex_02035c28(int index);
/* The conversions the CodeWarrior prototype makes at each call. */
#define ActorSlot_UnlinkByIndex_02035c28Narrow(a0) ActorSlot_UnlinkByIndex_02035c28((u16)(a0))
#endif
extern void Obj_ShutdownBase_02035554(void *entity);
extern void FreeRecordArrayAndReset_02035178(ActorRegistry *registry);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);
extern ActorRegistry *g_actorRegistry_0206083c;

void ShutdownAllActorSlots_0203666c(void)
{
    ActorRegistry *registry = g_actorRegistry_0206083c;
    int i;

    for (i = 0; i < 0x200; i++) {
        ActorSlot *slot = registry->slots[i];
        if (slot != NULL && (slot->flags & 4) && (slot->flags & 2) && (slot->flags & 0x40) == 0) {
            func_02035998Narrow(i);
            if (slot->flags & 2) {
                ActorSlot_UnlinkByIndex_02035c28Narrow(i);
            }
            Obj_ShutdownBase_02035554(g_actorRegistry_0206083c->slots[i]->entity);
            slot->flags = 0;
            registry->slots[i] = NULL;
        }
    }
    FreeRecordArrayAndReset_02035178(registry);
    if (registry->buffer != NULL) {
        NNSi_FndFreeFromDefaultHeap_0202a1c4(registry->buffer);
        registry->buffer = NULL;
    }
    registry->secondaryHead = NULL;
    registry->primaryHead = NULL;
    registry->rootHead = NULL;
    registry->secondaryTail = NULL;
    registry->primaryTail = NULL;
}

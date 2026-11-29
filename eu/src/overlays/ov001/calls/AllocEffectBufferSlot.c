#include "nitro/types.h"

typedef struct BufferSlot {
    u16 resourceId : 10;
    u16 kind : 6;
    u16 size;
    void *buffer;
} BufferSlot;

typedef struct EffectManager {
    u8 pad_000[0x138];
    BufferSlot slots[1];
} EffectManager;

typedef struct EffectEntry {
    u8 pad_00[0x3e];
    u16 resourceId;
    u8 pad_40[0x19];
    u8 slotIndex;
    u8 kind;
} EffectEntry;

extern EffectManager *gFieldEntryPoolManager;

extern void *NNS_FndAllocFromDefaultExpHeapEx(u32 size, int alignment);

void *AllocEffectBufferSlot(EffectEntry *entry, u32 size)
{
    BufferSlot *slots = gFieldEntryPoolManager->slots;
    BufferSlot *slot = &slots[entry->slotIndex];

    slot->kind = entry->kind;
    slot->resourceId = entry->resourceId;
    slot->size = size;
    return slot->buffer = NNS_FndAllocFromDefaultExpHeapEx(size, -4);
}

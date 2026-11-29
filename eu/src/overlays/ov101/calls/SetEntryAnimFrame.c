#include "nitro/types.h"

typedef struct {
    s32 recordIndex;
    u8 pad_04[0x18];
} SlotEntry;

typedef struct {
    u8 pad_0000[0x184];
    u8 slotLists[2][0x6434];
    SlotEntry primaryEntries[12];
    SlotEntry secondaryEntries[12];
} Ov101State;

extern void IndexedRecord_ClearActive(void *recordBase, int recordIndex);
extern void SetIndexedRecordAnimationFrame(void *recordBase, int recordIndex, int frame);

void SetEntryAnimFrame(int listIndex, int entryIndex, int frame, Ov101State *state)
{
    void *slotList = state->slotLists[listIndex];
    SlotEntry *entry;

    if (listIndex == 0) {
        entry = &state->primaryEntries[entryIndex];
    } else {
        entry = &state->secondaryEntries[entryIndex];
    }

    IndexedRecord_ClearActive(slotList, entry->recordIndex);
    SetIndexedRecordAnimationFrame(slotList, entry->recordIndex, (u16)frame);
}

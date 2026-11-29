#include "nitro/types.h"

typedef struct EntryPair {
    u16 first;
    u16 second;
} EntryPair;

typedef struct EntryList {
    u8 pad_00[8];
    EntryPair entries[64];
    u8 count;
} EntryList;

typedef struct Session {
    u8 pad_000[0x20a];
    s16 unk_20A;
    u8 pad_20c[6];
    s16 unk_212;
    u32 unk_214_0 : 3;
    u32 suppressRefresh : 1;
    u32 forceRefresh : 1;
} Session;

extern EntryList *gStageEventContext;
extern Session *gFieldSessionWork;
extern s32 GetFieldSessionState(void);
extern void ClearStageTablesIfActive(void);
extern void StageEvents_Trigger(u32 first, int second);

void TriggerQueuedStageEventPairs(void)
{
    EntryList *list = gStageEventContext;
    int index;

    if (GetFieldSessionState() != 10) {
        Session *session = gFieldSessionWork;
        if (!session->suppressRefresh) {
            if (session->forceRefresh || session->unk_20A != session->unk_212) {
                ClearStageTablesIfActive();
            }
        }
    }
    for (index = 0; index < list->count; index++) {
        StageEvents_Trigger((u16)list->entries[index].first, (u16)list->entries[index].second);
    }
}

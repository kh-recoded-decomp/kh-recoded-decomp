#include "nitro/types.h"

typedef struct LevelInfo {
    u8 pad_00[2];
    u16 level;
    u16 nextLevel;
} LevelInfo;

typedef struct PartyActor {
    u8 pad_000[0x1d4];
    LevelInfo *levelInfo;
    u8 pad_1d8[0xc];
    void (*onIdle)(struct PartyActor *actor);
    u8 pad_1e8[4];
    void (*onFrozen)(struct PartyActor *actor, int arg);
} PartyActor;

typedef struct PartyEntry {
    u32 unk0;
    PartyActor *actor;
    u8 motion[0x1c];
    u16 flags;
    u8 pad_26[2];
} PartyEntry;

typedef struct PartyManager {
    u32 unk0;
    PartyEntry entries[3];
    int entryCount;
    u8 pad_80[0xc];
    void *active;
    u8 pad_90[0xc];
    int frameArg;
    u8 pad_a0[0x14];
    s16 groupId;
} PartyManager;

typedef struct GroupRequest {
    u8 kind;
    u8 pad_01[0x24];
    u8 enabled;
    u8 pad_26[6];
} GroupRequest;

typedef struct ItemSlots {
    u8 pad_000[0x100];
    int count;
} ItemSlots;

typedef struct SelectionRecord {
    u8 pad_00[0x2c];
    ItemSlots items;
} SelectionRecord;

extern PartyManager *data_ov001_020a049c;
extern void func_ov021_020a746c(void *motion);
extern void WakeNearbyIdleNodes_02066874(int target);
extern void UpdateAllTrackedProbes_0206c9fc(int arg);
extern int ApplyPendingLevelUps_0206ccd8(void);
extern void func_ov021_020a8ab4(GroupRequest *request);
extern int IsGroupMemberActive_020a8d1c(int groupId, int index);
extern int func_ov021_020a8ca0(GroupRequest *request, int groupId);
extern void func_ov021_020a8d54(int groupId, int index, int a, int b);
extern void FlushHudWidgetAndSetState_020724e0(u8 value, u16 level, u16 nextLevel);
extern BOOL func_ov001_0206e2d0(void);
extern SelectionRecord *GetOverlaySelectionRecord(int index);
extern int AddSlotItemUses_02050408(int order);
extern void func_ov001_020784a4(s32 id, s32 uses);

void UpdatePartyEntries_0206d95c(int arg)
{
    PartyManager *manager = data_ov001_020a049c;
    PartyManager *current;
    PartyEntry *entry;
    PartyActor *actor;
    GroupRequest request;
    ItemSlots *items;
    int amount;
    int i;

    if (manager == NULL || manager->active == NULL) {
        return;
    }
    manager->frameArg = arg;
    for (i = 0; i < manager->entryCount; i++) {
        entry = &data_ov001_020a049c->entries[i];
        if ((entry->flags & 4) > 0) {
            actor = entry->actor;
            if (actor != NULL && actor->onFrozen != NULL) {
                actor->onFrozen(actor, arg);
            }
        } else {
            if ((entry->flags & 0x10) <= 0 && (entry->flags & 0x20) <= 0) {
                func_ov021_020a746c(entry->motion);
            }
            WakeNearbyIdleNodes_02066874((s8)i);
            actor = entry->actor;
            if (actor != NULL && actor->onIdle != NULL) {
                actor->onIdle(actor);
            }
        }
    }
    UpdateAllTrackedProbes_0206c9fc(arg);
    current = data_ov001_020a049c;
    if ((current->entries[0].flags & 0x14) > 0) {
        return;
    }
    if (current->entries[0].actor != NULL && (amount = ApplyPendingLevelUps_0206ccd8()) > 0) {
        func_ov021_020a8ab4(&request);
        request.kind = 0;
        request.enabled = 1;
        if (IsGroupMemberActive_020a8d1c(manager->groupId, 0) == 0) {
            func_ov021_020a8ca0(&request, manager->groupId);
        } else {
            func_ov021_020a8d54(manager->groupId, 0, -1, -1);
        }
        FlushHudWidgetAndSetState_020724e0(amount, current->entries[0].actor->levelInfo->nextLevel,
                                           current->entries[0].actor->levelInfo->level);
    }
    if (func_ov001_0206e2d0()) {
        i = 0;
        items = &GetOverlaySelectionRecord(0)->items;
        for (; i < items->count; i++) {
            amount = AddSlotItemUses_02050408(i);
            if (amount > 0) {
                func_ov001_020784a4((u16)i, (u16)amount);
            }
        }
    }
}

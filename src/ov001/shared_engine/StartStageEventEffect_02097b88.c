#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct SmallRecord {
    u8 pad_00[4];
    s8 effectId;
} SmallRecord;

typedef struct StageActor {
    u8 pad_000[0xB8];
    VecFx32 effectPos;
    u8 pad_0C4[0x1A8];
    u32 stateBits : 31;
    u32 stateTop : 1;
    u8 pad_270[0x50];
    VecFx32 position;
} StageActor;

typedef struct StageEvent {
    u8 pad_00[9];
    u8 kind;
    u8 pad_0A[6];
    u16 actorId;
    u16 objectId;
    u8 pad_14[6];
    u16 recordIndex;
    u8 pad_1C[0x47];
    u8 effectArg;
    u8 pad_64[8];
    u8 soundArg;
    u8 pad_6D[0x2F];
    u32 soundParam;
} StageEvent;

extern u16 *GetStageObjectHandle_0209c0c4(u32 id);
extern StageActor *GetStageActor_0209c040(int id);
extern SmallRecord *GetSmallTableEntry_0209c340(int index);
extern void func_ov001_02066684(int effectId, VecFx32 *position, int arg, int flags);
extern void func_ov001_02068abc(s32 objectType, s32 recordIndex, VecFx32 *position, u32 param, int arg);
extern void func_ov001_0209ce10(StageEvent *event);

void StartStageEventEffect_02097b88(StageEvent *event)
{
    u16 *object;
    StageActor *actor;
    SmallRecord *record;

    if (event == NULL || event->actorId == 0) {
        return;
    }
    object = GetStageObjectHandle_0209c0c4(event->objectId);
    if (object == NULL) {
        return;
    }
    actor = GetStageActor_0209c040((s16)event->actorId);
    if (actor == NULL) {
        return;
    }
    if (event->kind != 4 && (actor->stateBits & 1)) {
        return;
    }
    if (event->recordIndex == 0xFFFF) {
        return;
    }
    record = GetSmallTableEntry_0209c340(event->recordIndex);
    if (record == NULL) {
        return;
    }
    func_ov001_02066684(record->effectId, &actor->effectPos, (u8)event->effectArg, 0);
    func_ov001_02068abc((u16)(*object), (u16)event->recordIndex, &actor->position, event->soundParam, (u8)event->soundArg);
    func_ov001_0209ce10(event);
}

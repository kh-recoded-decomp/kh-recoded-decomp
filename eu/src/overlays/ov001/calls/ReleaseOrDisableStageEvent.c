#include "nitro/types.h"

extern u32 LookupPairValue_0206881c(u32 key);
extern s32 GetFieldSessionState(void);
extern void TryTriggerGroupEvent(u32 param);
extern void StageEvents_Disable(u32 param);
extern void StageEvent_ReleaseHoldBit1(int param);

void ReleaseOrDisableStageEvent(u32 value, s32 hasValue, s32 flag)
{
    s32 mode;

    if (hasValue == 0) {
        value = LookupPairValue_0206881c(value);
    }
    mode = GetFieldSessionState();
    if (mode == 6) {
        TryTriggerGroupEvent(value);
    }
    if (flag != 0) {
        StageEvents_Disable((u16)(value & 0xffff));
        return;
    }
    StageEvent_ReleaseHoldBit1((u16)(value & 0xffff));
}

#include "nitro/types.h"

extern u16 FindActorResourceIndexByName();
extern u32 GetNodePosition();
extern u32 ResolveStageActorRef();
extern u32 ResolveTaggedValueRef();
extern u32 TaggedValueToInt(s16 *tagged);
extern u32 ResolveStageScriptCommandDataOffset();

u32 StageScriptVec_GetActorNodePosition(int self, int args)
{
    s32 resolved;
    u32 value;
    s32 target;

    resolved = ResolveTaggedValueRef(self, args + 8);
    value = TaggedValueToInt(ResolveTaggedValueRef(self, args + 0x10));
    target = ResolveStageActorRef(self, value);
    if (target == 0) {
        return 0;
    }
    value = ResolveStageScriptCommandDataOffset(self, *(u32 *)(resolved + 4));
    value = FindActorResourceIndexByName(target, value);
    GetNodePosition(target, value, self + 0x34);
    return 0;
}

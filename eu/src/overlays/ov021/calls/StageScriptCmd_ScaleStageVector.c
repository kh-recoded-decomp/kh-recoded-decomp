#include "nitro/types.h"

extern u32 FX_Mul();
extern u32 GetStageManager();
extern u32 ResolveTaggedValueRef(void *context, void *value);
extern u32 TaggedValueToFixed();

u32 StageScriptCmd_ScaleStageVector(u32 self, int args)
{
    s32 base;
    u32 factor;
    s32 state;
    u32 scaled;

    base = ResolveTaggedValueRef(self, args);
    factor = ResolveTaggedValueRef(self, args + 8);
    state = GetStageManager();
    scaled = TaggedValueToFixed(factor);
    scaled = FX_Mul(*(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e60), scaled);
    *(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e60) = scaled;
    scaled = TaggedValueToFixed(factor);
    scaled = FX_Mul(*(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e64), scaled);
    *(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e64) = scaled;
    factor = TaggedValueToFixed(factor);
    factor = FX_Mul(*(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e68), factor);
    *(u32 *)(state + *(s32 *)(base + 4) * 0xc + 0x18e68) = factor;
    return 0;
}

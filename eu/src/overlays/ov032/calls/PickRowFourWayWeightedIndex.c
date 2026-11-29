#include "nitro/types.h"

extern u8 *GetRowDefinition(void *param0, s32 param1);
extern int PickWeightedIndex(void *dst, s32 count);

int PickRowFourWayWeightedIndex(void *param0, s32 param1) {
    u8 *entry = GetRowDefinition(param0, param1);
    return PickWeightedIndex(entry + 0x1b, 4);
}

#include "nitro/types.h"

typedef struct {
    u8 pad_00[0xc];
    int *bits;
} CardThreadState;

extern CardThreadState g_cardThreadState_0205fe00;
extern u32 SetPackedBit(int *bitWords, int bitIndex);

u32 SetGlobalPackedBit_02027320(int bitIndex)
{
    return SetPackedBit(g_cardThreadState_0205fe00.bits, bitIndex);
}

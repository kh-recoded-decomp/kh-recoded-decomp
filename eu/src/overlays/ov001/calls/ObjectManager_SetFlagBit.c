#include "nitro/types.h"

extern u32 gFieldObjectClassManager;
extern unsigned int SetPackedBit(void *bitfield, u32 bit);

unsigned int ObjectManager_SetFlagBit(u32 bit)
{
    return SetPackedBit((void *)(gFieldObjectClassManager + 0x120), bit);
}

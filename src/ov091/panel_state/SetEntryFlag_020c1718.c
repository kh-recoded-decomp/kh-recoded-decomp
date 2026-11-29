#include "nitro/types.h"

typedef struct {
    u8 pad_00[0xcbc0];
    u32 entryFlags[1];
} MenuScene;

extern MenuScene *g_menuScene_020c3720;
extern unsigned int SetPackedBit(u32 *bitWords, int bitIndex);

unsigned int SetEntryFlag_020c1718(int flagSet, int entryIndex)
{
    return SetPackedBit(&g_menuScene_020c3720->entryFlags[flagSet], entryIndex);
}

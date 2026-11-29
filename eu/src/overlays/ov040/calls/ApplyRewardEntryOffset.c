#include "nitro/types.h"

extern unsigned int LoadMovieCounter(void);
extern void StoreMovieCounter(int entry, unsigned int value);

void ApplyRewardEntryOffset(int entry, int offset)
{
    int baseValue;

    if (entry != 0) {
        baseValue = LoadMovieCounter();
        StoreMovieCounter(entry, baseValue + offset);
    }
}

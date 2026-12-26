#include "nitro/types.h"

#if defined(__MWERKS__)
extern unsigned int LoadMovieCounter(void);
#else
extern unsigned int LoadMovieCounter(int which);
#endif
extern void StoreMovieCounter(int entry, unsigned int value);

void ApplyRewardEntryOffset(int entry, int offset)
{
    int baseValue;

    if (entry != 0) {
#if defined(__MWERKS__)
        baseValue = LoadMovieCounter();
#else /* still in r0 on the DS */
        baseValue = LoadMovieCounter(entry);
#endif
        StoreMovieCounter(entry, baseValue + offset);
    }
}

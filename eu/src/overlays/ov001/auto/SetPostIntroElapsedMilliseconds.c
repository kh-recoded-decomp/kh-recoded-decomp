#include "nitro/types.h"

extern u8 *gSessionTimerWork;

u32 SetPostIntroElapsedMilliseconds(u32 value)
{
    *(u32 *)(gSessionTimerWork + 0x8) = value;
    return value;
}

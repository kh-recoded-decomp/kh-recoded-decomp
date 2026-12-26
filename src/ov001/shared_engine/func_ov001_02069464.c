#include "nitro/types.h"

extern u8 func_ov001_02068dcc(u32 mask);
#if !defined(__MWERKS__)
extern int PollTimerTask_02069400();
extern int func_ov001_02069434();
#endif

BOOL func_ov001_02069464(u32 *slot)
{
    u8 result;

    if (*(char *)(slot + 4) == 1) {
        if (0 < (int)slot[3]) {
            result = func_ov001_02068dcc(0xffffffff);
            *(u8 *)((int)slot + 0x11) = result;
#if defined(__MWERKS__)
            *slot = 0x2069401;
#else
            *slot = (u32)PollTimerTask_02069400;
#endif
            return 0;
        }
#if defined(__MWERKS__)
        *slot = 0x2069435;
#else
        *slot = (u32)func_ov001_02069434;
#endif
    }
    return 1;
}

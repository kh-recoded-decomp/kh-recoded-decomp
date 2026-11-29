#include "nitro/types.h"

typedef enum {
    PM_LCD_POWER_OFF = 0,
    PM_LCD_POWER_ON = 1
} PMLCDPower;

extern PMLCDPower PM_GetLCDPower_02010a08(void);
#if defined(__MWERKS__)
extern u32 PMi_SendChannelValueSync_02010448(u32 channel, u16 value, u32 reserved);
#define PMi_SendChannelValueSync_02010448Narrow PMi_SendChannelValueSync_02010448
#else
extern u32 PMi_SendChannelValueSync_02010448(u32 channel, u32 value, u32 reserved);
/* The conversions the CodeWarrior prototype makes at each call. */
#define PMi_SendChannelValueSync_02010448Narrow(a0, a1, a2) PMi_SendChannelValueSync_02010448(a0, (u16)(a1), a2)
#endif

u32 PMi_SetAmp_020105a8(u32 status)
{
    if (PM_GetLCDPower_02010a08() != 0) {
        return PMi_SendChannelValueSync_02010448Narrow(0x10, status, 0);
    }

    return 0;
}

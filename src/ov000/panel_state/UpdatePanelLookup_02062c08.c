#include "nitro/types.h"

typedef struct {
    u8 pad_00[0x6690];
    u32 lookup;
} Panel;

#if defined(__MWERKS__)
extern u16 func_0202b788(void);
#else
extern s16 func_0202b788();
#endif
#if defined(__MWERKS__)
extern void func_02027360(int opcode, int channel, u16 value);
#define func_02027360Narrow func_02027360
#else
extern void func_02027360(int opcode, int channel, u32 value);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02027360Narrow(a0, a1, a2) func_02027360(a0, a1, (u16)(a2))
#endif
extern u32 func_0202a448(void *table, int index);
extern int func_0204ded4(int flag);
extern void func_0204dd4c(int param1, int param2);

extern u32 data_ov000_020639b8;

void UpdatePanelLookup_02062c08(Panel *panel)
{
    u16 value = func_0202b788();

    func_02027360Narrow(0x1a02, 3, value);
    panel->lookup = func_0202a448(&data_ov000_020639b8, 0);
    if (func_0204ded4(0) != 0) {
        return;
    }
    func_0204dd4c(0, 0);
}

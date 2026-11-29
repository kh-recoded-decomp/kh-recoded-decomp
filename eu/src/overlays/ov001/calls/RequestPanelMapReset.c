#include "nitro/types.h"

extern u32 IsPanelMapUpdateAllowed();
extern void ResetMapMenuScreen(void);

extern u32 gSubscenePanelWork;

void RequestPanelMapReset(void)
{
    u32 ready;

    *(u32 *)(gSubscenePanelWork + 0x50) = 0xfffffffe;
#if defined(__MWERKS__)
    ready = IsPanelMapUpdateAllowed();
#else
    /* The ROM calls it with the panel work still in r0 from the store above; CodeWarrior would
       load the global again for an argument. */
    ready = IsPanelMapUpdateAllowed(gSubscenePanelWork);
#endif
    if (ready != 0) {
        ResetMapMenuScreen();
    }
}

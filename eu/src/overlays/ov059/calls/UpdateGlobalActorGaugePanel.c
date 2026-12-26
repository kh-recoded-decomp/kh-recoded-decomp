#include "nitro/types.h"

extern u32 gOverlay059ActorGlobalStorage;
extern u32 GaugePanel_Update;

void UpdateGlobalActorGaugePanel(void) {
#if defined(__MWERKS__)
    ((void (*)(u32))&GaugePanel_Update)(gOverlay059ActorGlobalStorage + 5412);
#else /* the owner is still in r1 on the DS */
    ((void (*)(u32, u32))&GaugePanel_Update)(gOverlay059ActorGlobalStorage + 5412, gOverlay059ActorGlobalStorage);
#endif
}

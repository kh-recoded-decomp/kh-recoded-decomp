#include "nitro/types.h"

extern void PlaySoundEffect(int a, int b);
extern void SelectWidgetAndSlideOut(void *widget);

void WirelessCardSlot1_SelectAndSlideOutWithSound(void *arg0) {
    SelectWidgetAndSlideOut(arg0);
    PlaySoundEffect(2, 1);
}

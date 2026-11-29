#include "nitro/types.h"

extern u32 gTrophyPopupWorkStorage;
extern u32 TrophyPopup_GetState();

BOOL TrophyPopup_GetCurrentState(void) {
  return TrophyPopup_GetState(gTrophyPopupWorkStorage + 44);
}

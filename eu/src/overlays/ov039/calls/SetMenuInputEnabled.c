#include "nitro/types.h"

extern u32 gMenuOverlayWork;
extern u32 SetMenuButtonsEnabled(BOOL enable);

void SetMenuInputEnabled(u32 value) {
  SetMenuButtonsEnabled(value);
  *(u32 *)(gMenuOverlayWork + 0xca10) = value;
}

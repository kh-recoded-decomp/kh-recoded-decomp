#include "nitro/types.h"

extern u32 PlaySoundEffect();
extern u32 StartSubScene();
extern u32 RuntimeState_SetObjectId();
extern u32 GetTheaterReportPhase(u32 argument0);

void CancelTheaterEntrySelection(u32 arg0) {
  int state;

  state = GetTheaterReportPhase(arg0);
  if (state != 3) {
    return;
  }
  RuntimeState_SetObjectId(0xffffffff);
  StartSubScene(0xffffffff,0xffffffff,1);
  PlaySoundEffect(0,3);
}

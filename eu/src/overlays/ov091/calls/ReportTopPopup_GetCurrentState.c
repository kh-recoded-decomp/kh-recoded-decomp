#include "nitro/types.h"

extern u32 gReportTopPopupWork;
extern u32 ReportTopPopup_GetState();

s32 ReportTopPopup_GetCurrentState(void) {
  return ReportTopPopup_GetState(gReportTopPopupWork + 44);
}

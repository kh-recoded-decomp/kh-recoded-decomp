#include "nitro/types.h"

extern u32 gTextWindowResourceTable;
extern u32 FreeResourceBufferAndProbeHeap();

u32 ReleaseTextWindowFonts(void) {
  FreeResourceBufferAndProbeHeap(gTextWindowResourceTable + 0x68a8);
  return FreeResourceBufferAndProbeHeap(gTextWindowResourceTable + 0x644c);
}

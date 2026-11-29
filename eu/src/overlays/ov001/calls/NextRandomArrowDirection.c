#include "nitro/types.h"

extern u32 NextSharedRandom16Scaled();

u32 NextRandomArrowDirection(void) {
  NextSharedRandom16Scaled(10);
  return NextSharedRandom16Scaled(4);
}

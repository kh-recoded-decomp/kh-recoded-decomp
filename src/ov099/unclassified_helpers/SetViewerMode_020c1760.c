#include "nitro/types.h"

u32 SetViewerMode_020c1760(u32 mode, u8 *work) {
  *(u32 *)(work + 0xd6ec) = mode;
  *(u32 *)(work + 0xd6f0) = 0;
  *(u32 *)(work + 0xd6f4) = 0;
  return mode;
}

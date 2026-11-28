#include "nitro/types.h"

extern unsigned int GetEntryPoolObjectAtIndex(unsigned int pool, short index);

int FindLastLiveBlockInPreviousChain(int entry) {
  int selected;

  selected = 0;
  while( TRUE ) {
    if ((*(u16 *)(entry + 0x54) & 0x8000) == 0) {
      selected = entry;
    }
    if (*(short *)(entry + 0x56) < 0) break;
    entry = GetEntryPoolObjectAtIndex(*(unsigned int *)(entry + 4), *(short *)(entry + 0x56));
  }
  return selected;
}

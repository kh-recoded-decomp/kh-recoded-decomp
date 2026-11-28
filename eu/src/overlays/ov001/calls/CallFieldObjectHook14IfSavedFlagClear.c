#include "nitro/types.h"

typedef unsigned int code();

extern unsigned int IsObjectFlagClear(void *object);

unsigned int CallFieldObjectHook14IfSavedFlagClear(int entry, unsigned int value) {
  int active;
  unsigned int result;
  code *callback;

  active = IsObjectFlagClear(entry);
  if ((active != 0) && (callback = *(code **)(*(int *)(entry + 8) + 0x38), callback != (code *)0x0)) {
    result = (*callback)(entry,value);
    return result;
  }
  return 0;
}

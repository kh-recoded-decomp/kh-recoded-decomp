#include "src/overlays/ov001/FieldObjectCallbacks.h"

extern u32 ReadSessionPackedBits(int id, unsigned int kind);

BOOL IsObjectFlagClear(FieldObject *object)
{
    return (ReadSessionPackedBits((u16)object->id, (u8)object->kind) & 1) == 0;
}

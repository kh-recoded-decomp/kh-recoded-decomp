#include "nitro/types.h"

typedef struct {
    u8 pad_00[0x10];
    void *argBuffer;
} SyncObject;

extern BOOL func_0200a930(SyncObject *object, u32 type, BOOL wait);

BOOL SendSyncMessageArgs2_0200b5c4(SyncObject *object, u32 arg0, u32 arg1) {
    u32 buffer[2];
    object->argBuffer = buffer;
    buffer[0] = arg0;
    buffer[1] = arg1;
    return func_0200a930(object, 0x22, 1);
}

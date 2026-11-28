#include "nitro/types.h"

typedef struct {
    u8 pad_00[4];
    void *value;
} Context;

extern Context *func_ov017_020a4ee0(void *entry);

void *func_ov017_020a50d8(void *arg0)
{
    Context *context = func_ov017_020a4ee0(arg0);
    return context->value;
}

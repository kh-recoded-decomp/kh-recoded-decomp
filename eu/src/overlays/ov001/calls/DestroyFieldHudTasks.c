#include "nitro/types.h"

extern void DestroyTaskObjectWrapper(s32 task);

void DestroyFieldHudTasks(u32 context)
{
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x418));
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x414));
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x41c));
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x420));
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x424));
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x428));
    if (*(s32 *)(context + 0x430) != 0) {
        DestroyTaskObjectWrapper(*(s32 *)(context + 0x430));
    }
    if (*(s32 *)(context + 0x434) != 0) {
        DestroyTaskObjectWrapper(*(s32 *)(context + 0x434));
    }
    DestroyTaskObjectWrapper(*(u32 *)(context + 0x438));
}

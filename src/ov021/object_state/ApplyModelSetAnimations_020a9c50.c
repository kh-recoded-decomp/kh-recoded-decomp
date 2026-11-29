#include "nitro/types.h"

typedef struct ModelSet {
    u32 flags;
    u32 hasSub;
    u8 resource[0x220];
    void *sub;
} ModelSet;

typedef struct AnimIdList {
    u32 ids[5];
} AnimIdList;

extern const AnimIdList data_ov021_020b4fa8;
#if defined(__MWERKS__)
extern int *func_01ffb2f8(void *model, u16 id, int arg);
#define func_01ffb2f8Narrow func_01ffb2f8
#else
extern int *func_01ffb2f8(void *model, int id, int arg);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_01ffb2f8Narrow(a0, a1, a2) func_01ffb2f8(a0, (u16)(a1), a2)
#endif

void ApplyModelSetAnimations_020a9c50(ModelSet *set, int arg)
{
    int i;
    u32 id;
    AnimIdList list;

    if (!(set->flags & 1)) {
        return;
    }
    list = data_ov021_020b4fa8;
    for (i = 0; i < 5; i++) {
        id = list.ids[i];
        func_01ffb2f8Narrow(set->resource, id, arg);
        if (set->hasSub != 0 && set->sub != NULL) {
            func_01ffb2f8Narrow(set->sub, id, arg);
        }
    }
}

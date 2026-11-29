#include "nitro/types.h"
#include "nitro/fx_types.h"

/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern VecFx32 func_ov052_020d067c(void *actor, int slot);
#define func_ov052_020d067cValue func_ov052_020d067c
#else
extern void func_ov052_020d067c(VecFx32 *out, void *actor, int slot);
static inline VecFx32 func_ov052_020d067cValue(void *actor, int slot)
{
    VecFx32 out;

    func_ov052_020d067c(&out, actor, slot);
    return out;
}
#endif

VecFx32 GetSlot3WorldPosition_020cbfdc(void *actor)
{
    return func_ov052_020d067cValue(actor, 3);
}

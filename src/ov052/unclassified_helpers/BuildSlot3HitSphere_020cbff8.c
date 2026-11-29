#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollShape {
    void *geometry;
    VecFx32 boxMax;
    VecFx32 boxMin;
    s32 kind;
} CollShape;

typedef struct CollSphere {
    VecFx32 center;
    fx32 radius;
} CollSphere;

typedef struct HitActor {
    u8 pad_0000[0x9ac];
    u64 stateFlags;
    u8 pad_09b4[0x1038 - 0x9b4];
    CollSphere hitSphere;
} HitActor;

extern VecFx32 GetSlot3WorldPosition_020cbfdc(HitActor *actor);
/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern CollShape MakeSphereShape_0203ad14(CollSphere *sphere, const VecFx32 *center, fx32 radius);
#define MakeSphereShape_0203ad14Value MakeSphereShape_0203ad14
#else
extern void MakeSphereShape_0203ad14(CollShape *out, CollSphere *sphere, const VecFx32 *center, fx32 radius);
static inline CollShape MakeSphereShape_0203ad14Value(CollSphere *sphere, const VecFx32 *center, fx32 radius)
{
    CollShape out;

    MakeSphereShape_0203ad14(&out, sphere, center, radius);
    return out;
}
#endif

BOOL BuildSlot3HitSphere_020cbff8(HitActor *actor, CollShape *out)
{
    if (actor->stateFlags & 0x20820) {
        return FALSE;
    } else {
        VecFx32 center = GetSlot3WorldPosition_020cbfdc(actor);
        *out = MakeSphereShape_0203ad14Value(&actor->hitSphere, &center, 0x4cd);
        return TRUE;
    }
}

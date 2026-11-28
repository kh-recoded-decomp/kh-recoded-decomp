#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct Vec2Fx32 { fx32 x; fx32 y; } Vec2Fx32;

extern Vec2Fx32 ScaleFx32Pair_02040bcc(const Vec2Fx32 *pair, fx32 scale);
extern Vec2Fx32 AddFx32Pair_02040b98(const Vec2Fx32 *a, const Vec2Fx32 *b);

Vec2Fx32 ScaleAndOffsetFx32Pair_02040b44(fx32 scale, const Vec2Fx32 *pair, const Vec2Fx32 *offset)
{
#if !defined(__MWERKS__)
    /* Named storage for the structure results whose address is taken below. */
    Vec2Fx32 portResult0;
#endif
#if defined(__MWERKS__)
    return AddFx32Pair_02040b98(&ScaleFx32Pair_02040bcc(pair, scale), offset);
#else
    portResult0 = ScaleFx32Pair_02040bcc(pair, scale);
    return AddFx32Pair_02040b98(&portResult0, offset);
#endif
}

#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct Vec2Fx32 { fx32 x; fx32 y; } Vec2Fx32;

/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern Vec2Fx32 ScaleFx32Pair_02040bcc(const Vec2Fx32 *pair, fx32 scale);
#define ScaleFx32Pair_02040bccValue ScaleFx32Pair_02040bcc
#else
extern void ScaleFx32Pair_02040bcc(Vec2Fx32 *out, const Vec2Fx32 *pair, fx32 scale);
static inline Vec2Fx32 ScaleFx32Pair_02040bccValue(const Vec2Fx32 *pair, fx32 scale)
{
    Vec2Fx32 out;

    ScaleFx32Pair_02040bcc(&out, pair, scale);
    return out;
}
#endif
#if defined(__MWERKS__)
extern Vec2Fx32 AddFx32Pair_02040b98(const Vec2Fx32 *a, const Vec2Fx32 *b);
#define AddFx32Pair_02040b98Value AddFx32Pair_02040b98
#else
extern void AddFx32Pair_02040b98(Vec2Fx32 *out, const Vec2Fx32 *a, const Vec2Fx32 *b);
static inline Vec2Fx32 AddFx32Pair_02040b98Value(const Vec2Fx32 *a, const Vec2Fx32 *b)
{
    Vec2Fx32 out;

    AddFx32Pair_02040b98(&out, a, b);
    return out;
}
#endif

Vec2Fx32 ScaleAndOffsetFx32Pair_02040b44(fx32 scale, const Vec2Fx32 *pair, const Vec2Fx32 *offset)
{
#if !defined(__MWERKS__)
    /* Named storage for the structure results whose address is taken below. */
    Vec2Fx32 portResult0;
#endif
#if defined(__MWERKS__)
    return AddFx32Pair_02040b98Value(&ScaleFx32Pair_02040bccValue(pair, scale), offset);
#else
    portResult0 = ScaleFx32Pair_02040bccValue(pair, scale);
    return AddFx32Pair_02040b98Value(&portResult0, offset);
#endif
}

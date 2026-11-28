#pragma opt_propagation off
#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionDisc {
    VecFx32 center;
    fx32 radius;
    VecFx32 normal;
} CollisionDisc;

typedef struct CollisionEdge {
    VecFx32 vertex;
    VecFx32 direction;
} CollisionEdge;

typedef struct Vec2Fx32 {
    fx32 x;
    fx32 y;
} Vec2Fx32;

extern fx32 FX_Div_01ff9c84(fx32 numer, fx32 denom);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern void VEC_Normalize_01ff9f88(const VecFx32 *src, VecFx32 *dst);
extern int FixedPointMultiply12(int left, int right);
extern fx32 func_02047dac(fx32 value);
extern void NormalizeVectorOut_0204840c(VecFx32 *out, const VecFx32 *src);
extern void func_02048b30(VecFx32 *out, const VecFx32 *v, s32 scale);
extern void MultAddOut_02048c48(VecFx32 *out, fx32 scale, const VecFx32 *v, const VecFx32 *add);
extern void RemoveNormalComponent_02049898(VecFx32 *out, const VecFx32 *vec, const VecFx32 *normal, fx32 *outDot);
extern void SetFx32Pair_020498f8(Vec2Fx32 *out, fx32 a, fx32 b);
extern int Min_02049910(int a, int b);
extern void SwapAndNegateSecond_0204991c(fx32 *first, fx32 *second);
extern void AddFx32Pair_02049950(Vec2Fx32 *out, const Vec2Fx32 *a, const Vec2Fx32 *b);
extern void ScaleFx32Pair_02049984(Vec2Fx32 *out, const Vec2Fx32 *pair, fx32 scale);
extern fx32 ComputeOneMinusSquareFraction_02049d6c(fx32 value);
extern fx32 DotFx32Xy_0204a390(const Vec2Fx32 *a, const Vec2Fx32 *b);
extern fx32 NormalizeXy_0204a3e4(Vec2Fx32 *xy);

void SweepDiscAgainstEdge_0204970c(const VecFx32 *offset, CollisionDisc *disc, const CollisionEdge *edge, const VecFx32 *binormal, const VecFx32 *normal, const VecFx32 *velocity, fx32 distance, s8 sign, VecFx32 *out)
{
    VecFx32 perp;
    VecFx32 axis;
    VecFx32 rejected;
    VecFx32 normalized;
    VecFx32 scaled;
    VecFx32 blended;
    VecFx32 axisCopy;
    VecFx32 chosen;
    fx32 dot;
    Vec2Fx32 planar;
    Vec2Fx32 rim;
    Vec2Fx32 side;
    Vec2Fx32 dir;
    Vec2Fx32 pair;
    Vec2Fx32 sum;
    Vec2Fx32 alongPlanar;
    Vec2Fx32 alongSide;
    fx32 length;
    fx32 shrink;
    fx32 clamped;
    s32 facing;
    fx32 facingDot;

    RemoveNormalComponent_02049898(&rejected, &disc->normal, &edge->direction, &dot);
    perp = rejected;
    if (dot < 0xff0) {
        NormalizeVectorOut_0204840c(&normalized, &perp);
        chosen = normalized;
    } else {
        chosen = *binormal;
    }
    axisCopy = chosen;
    axis = axisCopy;
    SetFx32Pair_020498f8(&pair, VEC_DotProduct_01ff9e6c(binormal, &axis), VEC_DotProduct_01ff9e6c(normal, &axis));
    planar = pair;
    length = func_02047dac(dot);
    if (length > 0x10) {
        shrink = FixedPointMultiply12(func_02047dac(planar.x), FX_Div_01ff9c84(0x1000, length) - 0x1000);
    } else {
        shrink = 0;
    }
    shrink = FixedPointMultiply12(distance, shrink);
    clamped = Min_02049910(distance + shrink, disc->radius);
    rim.x = FX_Div_01ff9c84(sign * clamped, disc->radius);
    rim.y = ComputeOneMinusSquareFraction_02049d6c(rim.x);
    side = planar;
    SwapAndNegateSecond_0204991c(&side.x, &side.y);
    ScaleFx32Pair_02049984(&alongPlanar, &planar, DotFx32Xy_0204a390(&rim, &planar));
    ScaleFx32Pair_02049984(&alongSide, &side, FixedPointMultiply12(DotFx32Xy_0204a390(&rim, &side), length));
    AddFx32Pair_02049950(&sum, &alongPlanar, &alongSide);
    dir = sum;
    NormalizeXy_0204a3e4(&dir);
    facingDot = VEC_DotProduct_01ff9e6c(normal, offset);
    facing = -1;
    if (facingDot < 0) {
        facing = 1;
    }
    func_02048b30(&scaled, binormal, dir.x * facing);
    *out = scaled;
    MultAddOut_02048c48(&blended, dir.y, normal, out);
    *out = blended;
    VEC_Normalize_01ff9f88(out, out);
}

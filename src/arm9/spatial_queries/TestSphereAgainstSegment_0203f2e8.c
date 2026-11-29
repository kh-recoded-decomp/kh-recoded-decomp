#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionSphere {
    VecFx32 center;
    fx32 radius;
} CollisionSphere;

typedef struct CollisionSegment {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 length;
} CollisionSegment;

typedef struct SphereShapeRef {
    CollisionSphere *sphere;
} SphereShapeRef;

typedef struct SegmentShapeRef {
    CollisionSegment *segment;
} SegmentShapeRef;

typedef struct CollisionHit {
    fx32 depth;
    VecFx32 normal;
    fx32 time;
    u8 kind;
} CollisionHit;

extern fx32 func_01ffaff4(VecFx32 *src, VecFx32 *dst);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern int FixedPointMultiply12(int left, int right);
extern BOOL TestSphereAgainstPoint_0203d3d0(const VecFx32 *point, const CollisionSphere *sphere, CollisionHit *hit, u32 flags);
extern int Abs_0203f228(int value);
/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern VecFx32 SubtractVecFx32Into_0203f4a8(const VecFx32 *a, const VecFx32 *b);
#define SubtractVecFx32Into_0203f4a8Value SubtractVecFx32Into_0203f4a8
#else
extern void SubtractVecFx32Into_0203f4a8(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 SubtractVecFx32Into_0203f4a8Value(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    SubtractVecFx32Into_0203f4a8(&out, a, b);
    return out;
}
#endif
extern fx32 FX_DivQ27_0203f4d8(fx32 numer, fx32 denom);
extern VecFx32 ScaleVecFx32_0203f4fc(const VecFx32 *v, fx32 scale);
extern BOOL IsNearZeroVec_0203f534(const VecFx32 *vec);
#if defined(__MWERKS__)
extern VecFx32 ComputeNormalizedCross_0203f548(const VecFx32 *v);
#define ComputeNormalizedCross_0203f548Value ComputeNormalizedCross_0203f548
#else
extern void ComputeNormalizedCross_0203f548(VecFx32 *out, const VecFx32 *v);
static inline VecFx32 ComputeNormalizedCross_0203f548Value(const VecFx32 *v)
{
    VecFx32 out;

    ComputeNormalizedCross_0203f548(&out, v);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 NormalizeVec_0203f580(const VecFx32 *src);
#define NormalizeVec_0203f580Value NormalizeVec_0203f580
#else
extern void NormalizeVec_0203f580(VecFx32 *out, const VecFx32 *src);
static inline VecFx32 NormalizeVec_0203f580Value(const VecFx32 *src)
{
    VecFx32 out;

    NormalizeVec_0203f580(&out, src);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 GetSegmentPointAtTime_0203f5ac(const CollisionHit *hit, const CollisionSegment *segment);
#define GetSegmentPointAtTime_0203f5acValue GetSegmentPointAtTime_0203f5ac
#else
extern void GetSegmentPointAtTime_0203f5ac(VecFx32 *out, const CollisionHit *hit, const CollisionSegment *segment);
static inline VecFx32 GetSegmentPointAtTime_0203f5acValue(const CollisionHit *hit, const CollisionSegment *segment)
{
    VecFx32 out;

    GetSegmentPointAtTime_0203f5ac(&out, hit, segment);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 NormalizeVecAlt_0203f5d4(const VecFx32 *src);
#define NormalizeVecAlt_0203f5d4Value NormalizeVecAlt_0203f5d4
#else
extern void NormalizeVecAlt_0203f5d4(VecFx32 *out, const VecFx32 *src);
static inline VecFx32 NormalizeVecAlt_0203f5d4Value(const VecFx32 *src)
{
    VecFx32 out;

    NormalizeVecAlt_0203f5d4(&out, src);
    return out;
}
#endif
extern fx32 MultiplyShiftRight27_0203f600(fx32 a, fx32 b);
extern fx32 ComputeOneMinusSquareFraction_02049d6c(fx32 value);

BOOL TestSphereAgainstSegment_0203f2e8(SphereShapeRef *sphereRef, SegmentShapeRef *segmentRef, CollisionHit *hit, u32 flags)
{
#if !defined(__MWERKS__)
    /* Named storage for the structure results whose address is taken below. */
    VecFx32 portResult0;
#endif
    CollisionSphere *sphere = sphereRef->sphere;
    CollisionSegment *segment = segmentRef->segment;
    VecFx32 delta = SubtractVecFx32Into_0203f4a8Value(&sphere->center, &segment->start);
    fx32 distance = func_01ffaff4(&delta, &delta);
    VecFx32 direction = segment->direction;
    fx32 length = segment->length;
    fx32 cosine = VEC_DotProduct_01ff9e6c(&direction, &delta);
    fx32 perpendicular;
    fx32 along;

    if (cosine <= 0) {
        if (flags & 0x10) {
            if (hit != NULL) {
                hit->time = 0;
            }
            return TestSphereAgainstPoint_0203d3d0(&segment->start, sphere, hit, !(flags & 1));
        }
        return FALSE;
    }
    perpendicular = FixedPointMultiply12(ComputeOneMinusSquareFraction_02049d6c(cosine), distance);
    if (perpendicular > sphere->radius) {
        return FALSE;
    }
    if (hit == NULL) {
        return TRUE;
    }
    hit->kind = 1;
    along = FixedPointMultiply12(cosine, distance);
    hit->time = FX_DivQ27_0203f4d8(along - FixedPointMultiply12(cosine, sphere->radius), length);
    if (hit->time < -1) {
        hit->time = -1;
    }
    if (!(flags & 1)) {
        if (along <= length) {
            hit->depth = sphere->radius - perpendicular;
#if defined(__MWERKS__)
            VEC_Subtract_01ff9e3c(&delta, &ScaleVecFx32_0203f4fc(&direction, cosine), &delta);
#else
            portResult0 = ScaleVecFx32_0203f4fc(&direction, cosine);
            VEC_Subtract_01ff9e3c(&delta, &portResult0, &delta);
#endif
            if (IsNearZeroVec_0203f534(&delta)) {
                hit->normal = ComputeNormalizedCross_0203f548Value(&direction);
            } else {
                hit->normal = NormalizeVec_0203f580Value(&delta);
            }
            return TRUE;
        }
        return TestSphereAgainstPoint_0203d3d0(&segment->end, sphere, hit, !(flags & 1));
    } else {
        VecFx32 point = GetSegmentPointAtTime_0203f5acValue(hit, segment);
        VecFx32 offset = SubtractVecFx32Into_0203f4a8Value(&point, &sphere->center);
        hit->normal = NormalizeVecAlt_0203f5d4Value(&offset);
        hit->depth = MultiplyShiftRight27_0203f600(FixedPointMultiply12(length, Abs_0203f228(VEC_DotProduct_01ff9e6c(&direction, &hit->normal))), 0x8000000 - hit->time);
        return TRUE;
    }
}

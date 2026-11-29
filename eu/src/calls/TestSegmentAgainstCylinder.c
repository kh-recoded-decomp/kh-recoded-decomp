#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionCylinder {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 length;
    fx32 radius;
} CollisionCylinder;

typedef struct CylinderShapeRef {
    CollisionCylinder *cylinder;
    u8 pad_04[0x18];
    s32 kind;
} CylinderShapeRef;

typedef struct PenetrationResult {
    fx32 depth;
    VecFx32 axis;
    s8 axisSign;
    u8 featureId;
    u8 pad_12[2];
} PenetrationResult;

extern fx32 VEC_Mag(const VecFx32 *v);
extern fx32 VEC_NormalizeLength(VecFx32 *src, VecFx32 *dst);
extern fx32 ComputeDirectionalExtent(const CollisionCylinder *cylinder, const VecFx32 *dirA, s32 majorExtent, const VecFx32 *dirB);
extern void WritePenetrationContact(const PenetrationResult *result, void *contact, u32 flags);
/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern VecFx32 SubtractVecFx32Into(const VecFx32 *a, const VecFx32 *b);
#define SubtractVecFx32IntoValue SubtractVecFx32Into
#else
extern void SubtractVecFx32Into(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 SubtractVecFx32IntoValue(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    SubtractVecFx32Into(&out, a, b);
    return out;
}
#endif
extern BOOL IsNearOrigin(const VecFx32 *vec);
#if defined(__MWERKS__)
extern VecFx32 NormalizeVectorInto(const VecFx32 *src);
#define NormalizeVectorIntoValue NormalizeVectorInto
#else
extern void NormalizeVectorInto(VecFx32 *out, const VecFx32 *src);
static inline VecFx32 NormalizeVectorIntoValue(const VecFx32 *src)
{
    VecFx32 out;

    NormalizeVectorInto(&out, src);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 AddVecFx32Into(const VecFx32 *a, const VecFx32 *b);
#define AddVecFx32IntoValue AddVecFx32Into
#else
extern void AddVecFx32Into(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 AddVecFx32IntoValue(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    AddVecFx32Into(&out, a, b);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 NegateVecFx32Into(const VecFx32 *src);
#define NegateVecFx32IntoValue NegateVecFx32Into
#else
extern void NegateVecFx32Into(VecFx32 *out, const VecFx32 *src);
static inline VecFx32 NegateVecFx32IntoValue(const VecFx32 *src)
{
    VecFx32 out;

    NegateVecFx32Into(&out, src);
    return out;
}
#endif
#if defined(__MWERKS__)
extern PenetrationResult InitMaxDistanceHit(void);
#define InitMaxDistanceHitValue InitMaxDistanceHit
#else
extern void InitMaxDistanceHit(PenetrationResult *out);
static inline PenetrationResult InitMaxDistanceHitValue(void)
{
    PenetrationResult out;

    InitMaxDistanceHit(&out);
    return out;
}
#endif
extern BOOL TestSignedSeparatingAxis(fx32 extent, const VecFx32 *delta, const VecFx32 *axis, u8 featureId, PenetrationResult *result);
#if defined(__MWERKS__)
extern VecFx32 GetSegmentHalfDelta(const CollisionCylinder *cylinder);
#define GetSegmentHalfDeltaValue GetSegmentHalfDelta
#else
extern void GetSegmentHalfDelta(VecFx32 *out, const CollisionCylinder *cylinder);
static inline VecFx32 GetSegmentHalfDeltaValue(const CollisionCylinder *cylinder)
{
    VecFx32 out;

    GetSegmentHalfDelta(&out, cylinder);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 ComputeCrossProduct(const VecFx32 *a, const VecFx32 *b);
#define ComputeCrossProductValue ComputeCrossProduct
#else
extern void ComputeCrossProduct(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 ComputeCrossProductValue(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    ComputeCrossProduct(&out, a, b);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 ComputeVectorRejection(const VecFx32 *v, const VecFx32 *axis);
#define ComputeVectorRejectionValue ComputeVectorRejection
#else
extern void ComputeVectorRejection(VecFx32 *out, const VecFx32 *v, const VecFx32 *axis);
static inline VecFx32 ComputeVectorRejectionValue(const VecFx32 *v, const VecFx32 *axis)
{
    VecFx32 out;

    ComputeVectorRejection(&out, v, axis);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 GetSegmentHalfDirection(const CollisionCylinder *cylinder);
#define GetSegmentHalfDirectionValue GetSegmentHalfDirection
#else
extern void GetSegmentHalfDirection(VecFx32 *out, const CollisionCylinder *cylinder);
static inline VecFx32 GetSegmentHalfDirectionValue(const CollisionCylinder *cylinder)
{
    VecFx32 out;

    GetSegmentHalfDirection(&out, cylinder);
    return out;
}
#endif
extern void SetCollisionTestVectorComponents(VecFx32 *out, fx32 x, fx32 y, fx32 z);
extern fx32 AbsDotProduct(const VecFx32 *a, const VecFx32 *b);
extern void GetPerpendicularVector(VecFx32 *out, const VecFx32 *v);
extern VecFx32 AverageVecs(s32 count, ...);

BOOL TestSegmentAgainstCylinder(CylinderShapeRef *segmentRef, CylinderShapeRef *cylinderRef, void *contact, u32 flags)
{
#if !defined(__MWERKS__)
    /* Named storage for the structure results whose address is taken below. */
    VecFx32 portResult0;
    VecFx32 portResult1;
    VecFx32 portResult2;
    VecFx32 portResult3;
#endif
    CollisionCylinder *segment = segmentRef->cylinder;
    CollisionCylinder *cylinder = cylinderRef->cylinder;
    BOOL isCapsule = cylinderRef->kind == 3;
    PenetrationResult result = InitMaxDistanceHitValue();
    VecFx32 segmentCenter = AverageVecs(2, &segment->start, &segment->end);
    VecFx32 cylinderCenter = AverageVecs(2, &cylinder->start, &cylinder->end);
    VecFx32 delta = SubtractVecFx32IntoValue(&segmentCenter, &cylinderCenter);
    VecFx32 normal;
    VecFx32 segmentHalf = GetSegmentHalfDeltaValue(segment);
    VecFx32 cylinderHalf = GetSegmentHalfDirectionValue(cylinder);
    VecFx32 cross = ComputeCrossProductValue(&segmentHalf, &cylinderHalf);
    BOOL parallel = IsNearOrigin(&cross);
    u8 i;

    if (parallel) {
#if defined(__MWERKS__)
        normal = ComputeVectorRejectionValue(&delta, &NormalizeVectorIntoValue(&segmentHalf));
#else
        portResult0 = NormalizeVectorIntoValue(&segmentHalf);
        normal = ComputeVectorRejectionValue(&delta, &portResult0);
#endif
        if (IsNearOrigin(&normal)) {
            GetPerpendicularVector(&normal, &segmentHalf);
        }
    } else {
        normal = cross;
    }
    VEC_NormalizeLength(&normal, &normal);
    if (!TestSignedSeparatingAxis(cylinder->radius, &delta, &normal, 0, &result)) {
        return FALSE;
    }
    {
        VecFx32 segmentAxis = segment->direction;
        VecFx32 cylinderAxis = cylinder->direction;
        fx32 length = cylinder->length;
        u8 j;

        if (!parallel) {
            VecFx32 *axes[2];
            VecFx32 *halves[2];
            axes[0] = &segmentAxis;
            axes[1] = &cylinderAxis;
            halves[0] = &segmentHalf;
            halves[1] = &cylinderHalf;
            for (i = 0; i < 2; i++) {
                VecFx32 *axis = axes[i];
                VecFx32 *otherHalf = halves[(u8)(i ^ 1)];
                fx32 extent;
#if defined(__MWERKS__)
                VecFx32 toNear = ComputeVectorRejectionValue(&AddVecFx32IntoValue(&delta, &NegateVecFx32IntoValue(otherHalf)), axis);
#else
                portResult1 = NegateVecFx32IntoValue(otherHalf);
                portResult2 = AddVecFx32IntoValue(&delta, &portResult1);
                VecFx32 toNear = ComputeVectorRejectionValue(&portResult2, axis);
#endif
#if defined(__MWERKS__)
                VecFx32 toFar = ComputeVectorRejectionValue(&AddVecFx32IntoValue(&delta, otherHalf), axis);
#else
                portResult3 = AddVecFx32IntoValue(&delta, otherHalf);
                VecFx32 toFar = ComputeVectorRejectionValue(&portResult3, axis);
#endif
                if (VEC_Mag(&toNear) < VEC_Mag(&toFar)) {
                    normal = NormalizeVectorIntoValue(&toNear);
                } else {
                    normal = NormalizeVectorIntoValue(&toFar);
                }
                extent = cylinder->radius;
                extent += AbsDotProduct(&segmentHalf, &normal);
                if (!TestSignedSeparatingAxis(extent, &delta, &normal, 2, &result)) {
                    return FALSE;
                }
            }
        }
        if (isCapsule) {
            for (j = 0; j < 2; j++) {
                VecFx32 segmentPoint = j == 0 ? segment->start : segment->end;
                u8 k;
                for (k = 0; k < 2; k++) {
                    VecFx32 cylinderPoint = k == 0 ? cylinder->start : cylinder->end;
                    VecFx32 diff = SubtractVecFx32IntoValue(&segmentPoint, &cylinderPoint);
                    if (IsNearOrigin(&diff)) {
                        SetCollisionTestVectorComponents(&normal, 0x1000, 0, 0);
                    } else {
                        normal = NormalizeVectorIntoValue(&diff);
                    }
                    {
                        fx32 segmentExtent = AbsDotProduct(&segmentHalf, &normal);
                        fx32 cylinderExtent = cylinder->radius + AbsDotProduct(&cylinderHalf, &normal);
                        if (!TestSignedSeparatingAxis(segmentExtent + cylinderExtent, &delta, &normal, 2, &result)) {
                            return FALSE;
                        }
                    }
                }
            }
        } else {
            normal = cylinderAxis;
            if (!TestSignedSeparatingAxis(AbsDotProduct(&segmentHalf, &normal) + ComputeDirectionalExtent(cylinder, &cylinderAxis, length * 2, &normal), &delta, &normal, 0, &result)) {
                return FALSE;
            }
        }
    }
    WritePenetrationContact(&result, contact, flags);
    return TRUE;
}

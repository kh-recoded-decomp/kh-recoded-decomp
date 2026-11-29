#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct CollisionSegment {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 length;
} CollisionSegment;

typedef struct CollisionCylinder {
    VecFx32 start;
    VecFx32 end;
    VecFx32 direction;
    fx32 halfLength;
    fx32 radius;
} CollisionCylinder;

typedef struct SegmentShapeRef {
    CollisionSegment *segment;
    u8 pad_04[0x18];
    s32 kind;
} SegmentShapeRef;

typedef struct CylinderShapeRef {
    CollisionCylinder *cylinder;
    u8 pad_04[0x18];
    s32 kind;
} CylinderShapeRef;

typedef struct SweepResult {
    s64 enterTime;
    s64 exitTime;
    VecFx32 enterAxis;
    fx32 minDepth;
    VecFx32 depthAxis;
    s8 depthSign;
    u8 depthFeature;
    u8 pad_2E[2];
    s8 enterSign;
    u8 touching;
    u8 enterFeature;
    u8 pad_33;
} SweepResult;

typedef struct CollisionDisc {
    VecFx32 center;
    fx32 radius;
    VecFx32 normal;
} CollisionDisc;

typedef struct CollisionLine {
    VecFx32 origin;
    VecFx32 direction;
} CollisionLine;

extern const VecFx32 data_02053438;
extern fx32 FX_Div_01ff9c84(fx32 numerator, fx32 denominator);
extern fx32 FX_Sqrt_01ff9cfc(fx32 value);
extern void VEC_Add_01ff9e0c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern fx32 VEC_Mag_01ff9f28(const VecFx32 *v);
extern void func_01ff9f88(const VecFx32 *src, VecFx32 *dst);
extern fx32 ComputeDirectionalExtent_0203d718(const CollisionCylinder *cylinder, const VecFx32 *dirA, s32 majorExtent, const VecFx32 *dirB);
extern BOOL func_0203fc24(const VecFx32 *v);
/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern VecFx32 func_0203ff74(const CollisionSegment *segment);
#define func_0203ff74Value func_0203ff74
#else
extern void func_0203ff74(VecFx32 *out, const CollisionSegment *segment);
static inline VecFx32 func_0203ff74Value(const CollisionSegment *segment)
{
    VecFx32 out;

    func_0203ff74(&out, segment);
    return out;
}
#endif
extern BOOL func_02040548(SegmentShapeRef *segmentRef, CylinderShapeRef *cylinderRef, void *contact, u32 flags);
extern BOOL func_020405b4(SegmentShapeRef *segmentRef, CylinderShapeRef *cylinderRef, void *contact, u32 flags);
#if defined(__MWERKS__)
extern VecFx32 ComputeVectorRejection_02040aec(const VecFx32 *v, const VecFx32 *axis);
#define ComputeVectorRejection_02040aecValue ComputeVectorRejection_02040aec
#else
extern void ComputeVectorRejection_02040aec(VecFx32 *out, const VecFx32 *v, const VecFx32 *axis);
static inline VecFx32 ComputeVectorRejection_02040aecValue(const VecFx32 *v, const VecFx32 *axis)
{
    VecFx32 out;

    ComputeVectorRejection_02040aec(&out, v, axis);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 func_02040fdc(const CollisionCylinder *cylinder);
#define func_02040fdcValue func_02040fdc
#else
extern void func_02040fdc(VecFx32 *out, const CollisionCylinder *cylinder);
static inline VecFx32 func_02040fdcValue(const CollisionCylinder *cylinder)
{
    VecFx32 out;

    func_02040fdc(&out, cylinder);
    return out;
}
#endif
extern BOOL func_0204792c(SweepResult *result, void *contact, u32 flags, const VecFx32 *velocity);
#if defined(__MWERKS__)
extern SweepResult func_02047cec(void);
#define func_02047cecValue func_02047cec
#else
extern void func_02047cec(SweepResult *out);
static inline SweepResult func_02047cecValue(void)
{
    SweepResult out;

    func_02047cec(&out);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 SubtractVecFx32Out_02047d2c(const VecFx32 *a, const VecFx32 *b);
#define SubtractVecFx32Out_02047d2cValue SubtractVecFx32Out_02047d2c
#else
extern void SubtractVecFx32Out_02047d2c(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 SubtractVecFx32Out_02047d2cValue(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    SubtractVecFx32Out_02047d2c(&out, a, b);
    return out;
}
#endif
extern BOOL func_02047d5c(fx32 extent, const VecFx32 *diff, const VecFx32 *axis, s32 feature, const VecFx32 *velocity, SweepResult *result, s64 *outTime);
extern fx32 func_02047dac(fx32 value);
#if defined(__MWERKS__)
extern VecFx32 AddVecFx32Out_02047f98(const VecFx32 *a, const VecFx32 *b);
#define AddVecFx32Out_02047f98Value AddVecFx32Out_02047f98
#else
extern void AddVecFx32Out_02047f98(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 AddVecFx32Out_02047f98Value(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    AddVecFx32Out_02047f98(&out, a, b);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 NegateVecFx32Out_02047fc8(const VecFx32 *v);
#define NegateVecFx32Out_02047fc8Value NegateVecFx32Out_02047fc8
#else
extern void NegateVecFx32Out_02047fc8(VecFx32 *out, const VecFx32 *v);
static inline VecFx32 NegateVecFx32Out_02047fc8Value(const VecFx32 *v)
{
    VecFx32 out;

    NegateVecFx32Out_02047fc8(&out, v);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 NormalizeVectorOut_0204840c(const VecFx32 *v);
#define NormalizeVectorOut_0204840cValue NormalizeVectorOut_0204840c
#else
extern void NormalizeVectorOut_0204840c(VecFx32 *out, const VecFx32 *v);
static inline VecFx32 NormalizeVectorOut_0204840cValue(const VecFx32 *v)
{
    VecFx32 out;

    NormalizeVectorOut_0204840c(&out, v);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 CrossProductOut_02048438(const VecFx32 *a, const VecFx32 *b);
#define CrossProductOut_02048438Value CrossProductOut_02048438
#else
extern void CrossProductOut_02048438(VecFx32 *out, const VecFx32 *a, const VecFx32 *b);
static inline VecFx32 CrossProductOut_02048438Value(const VecFx32 *a, const VecFx32 *b)
{
    VecFx32 out;

    CrossProductOut_02048438(&out, a, b);
    return out;
}
#endif
extern BOOL func_02048ac4(const VecFx32 *v);
extern s32 func_02048ad8(fx32 value);
#if defined(__MWERKS__)
extern VecFx32 func_02048af0(const VecFx32 *v, const VecFx32 *axis);
#define func_02048af0Value func_02048af0
#else
extern void func_02048af0(VecFx32 *out, const VecFx32 *v, const VecFx32 *axis);
static inline VecFx32 func_02048af0Value(const VecFx32 *v, const VecFx32 *axis)
{
    VecFx32 out;

    func_02048af0(&out, v, axis);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 func_02048b30(const VecFx32 *v, fx32 scale);
#define func_02048b30Value func_02048b30
#else
extern void func_02048b30(VecFx32 *out, const VecFx32 *v, fx32 scale);
static inline VecFx32 func_02048b30Value(const VecFx32 *v, fx32 scale)
{
    VecFx32 out;

    func_02048b30(&out, v, scale);
    return out;
}
#endif
extern s32 Max_02048b68(s32 a, s32 b);
extern fx32 func_02048b74(fx32 value);
extern fx32 Vec_DotSelf_02048bac(const VecFx32 *v);
extern void BlendVectorsBySqrtComplementPositive_02048bbc(VecFx32 *a, const VecFx32 *b, fx32 t, VecFx32 *out);
#if defined(__MWERKS__)
extern CollisionLine func_02048bd0(const VecFx32 *origin, const VecFx32 *direction);
#define func_02048bd0Value func_02048bd0
#else
extern void func_02048bd0(CollisionLine *out, const VecFx32 *origin, const VecFx32 *direction);
static inline CollisionLine func_02048bd0Value(const VecFx32 *origin, const VecFx32 *direction)
{
    CollisionLine out;

    func_02048bd0(&out, origin, direction);
    return out;
}
#endif
#if defined(__MWERKS__)
extern VecFx32 func_02048c10(const VecFx32 *v, fx32 length);
#define func_02048c10Value func_02048c10
#else
extern void func_02048c10(VecFx32 *out, const VecFx32 *v, fx32 length);
static inline VecFx32 func_02048c10Value(const VecFx32 *v, fx32 length)
{
    VecFx32 out;

    func_02048c10(&out, v, length);
    return out;
}
#endif
extern void MultAddOut_02048c48(VecFx32 *dst, fx32 scale, const VecFx32 *v, const VecFx32 *add);
extern void func_0204970c(const VecFx32 *delta, const CollisionDisc *disc, const CollisionLine *line, const VecFx32 *normal, const VecFx32 *perp, const VecFx32 *velocity, fx32 gap, s8 sign, VecFx32 *axis);
extern fx32 ComputeOneMinusSquareFraction_02049d6c(fx32 value);
extern fx32 AbsDotProduct_0204a96c(const VecFx32 *a, const VecFx32 *b);
extern fx32 func_0204a9b4(VecFx32 *v);
extern BOOL func_0204a9e4(const VecFx32 *a, const VecFx32 *b, VecFx32 *cross);
extern VecFx32 func_0204ad4c(const VecFx32 *v);
extern VecFx32 func_0204aea8(const VecFx32 *v, const VecFx32 *normal);
extern VecFx32 func_0204b604(s32 count, ...);

BOOL SweepSegmentAgainstCylinder_02048468(SegmentShapeRef *segmentRef, CylinderShapeRef *cylinderRef, void *contact, u32 flags, const VecFx32 *velocity)
{
#if !defined(__MWERKS__)
    /* Named storage for the structure results whose address is taken below. */
    VecFx32 portResult0;
    VecFx32 portResult1;
    VecFx32 portResult2;
    CollisionLine portResult3;
#endif
    u8 i;
    CollisionSegment *segment = segmentRef->segment;
    CollisionCylinder *cylinder = cylinderRef->cylinder;

    if (!(flags & 4)) {
        SegmentShapeRef swappedRef;
        CollisionSegment moved = *segment;
        moved.end = AddVecFx32Out_02047f98Value(&moved.end, velocity);
        swappedRef.segment = &moved;
        if (cylinderRef->kind == 3) {
            return func_02040548(&swappedRef, cylinderRef, contact, flags & 1);
        }
        return func_020405b4(&swappedRef, cylinderRef, contact, flags & 1);
    }
    {
        BOOL isCapsule = cylinderRef->kind == 3;
        SweepResult result = func_02047cecValue();
        VecFx32 axis;
        VecFx32 centerA = func_0204b604(2, &segment->start, &segment->end);
        VecFx32 centerB = func_0204b604(2, &cylinder->start, &cylinder->end);
        VecFx32 delta = SubtractVecFx32Out_02047d2cValue(&centerA, &centerB);
        VecFx32 halfA = func_0203ff74Value(segment);
        VecFx32 halfB = func_02040fdcValue(cylinder);
        VecFx32 dir = NormalizeVectorOut_0204840cValue(velocity);
        VecFx32 cross = CrossProductOut_02048438Value(&halfA, &halfB);
        BOOL parallel = func_02048ac4(&cross);

        if (parallel) {
            VecFx32 sideAxis;
            if (func_0204a9e4(&cylinder->direction, &dir, &sideAxis)) {
                axis = func_0204aea8(&delta, &cylinder->direction);
            } else {
                VecFx32 normal = NormalizeVectorOut_0204840cValue(&sideAxis);
                VecFx32 slide = func_0204aea8(&dir, &cylinder->direction);
                s32 sign = func_02048ad8(VEC_DotProduct_01ff9e6c(&slide, &delta));
                VecFx32 offset = func_02048af0Value(&delta, &normal);
                VecFx32 along = func_02048b30Value(&slide, sign * FX_Sqrt_01ff9cfc(Max_02048b68(func_02048b74(cylinder->radius) - Vec_DotSelf_02048bac(&offset), 0)));
                VEC_Add_01ff9e0c(&offset, &along, &axis);
                if (func_0203fc24(&axis)) {
                    axis = func_0204ad4c(&cylinder->direction);
                }
                func_0204a9b4(&axis);
            }
        } else {
            func_01ff9f88(&cross, &axis);
        }
        if (!func_02047d5c(cylinder->radius, &delta, &axis, (u8)0, velocity, &result, NULL)) {
            return FALSE;
        }
        {
            VecFx32 dirA = segment->direction;
            VecFx32 dirB = cylinder->direction;
            fx32 halfLengthB = cylinder->halfLength;

            if (!parallel) {
                const VecFx32 *axes[2];
                const VecFx32 *halves[2];

                axes[0] = &dirA;
                axes[1] = &dirB;
                halves[0] = &halfA;
                halves[1] = &halfB;
                for (i = 0; i < 2; i++) {
                    u8 other = i ^ 1;
                    const VecFx32 *ownAxis = axes[i];
                    VecFx32 side = CrossProductOut_02048438Value(ownAxis, &dir);
                    fx32 extent;

                    if (func_02048ac4(&side)) {
#if defined(__MWERKS__)
                        VecFx32 rejA = ComputeVectorRejection_02040aecValue(&AddVecFx32Out_02047f98Value(&delta, &NegateVecFx32Out_02047fc8Value(halves[other])), ownAxis);
#else
                        portResult0 = NegateVecFx32Out_02047fc8Value(halves[other]);
                        portResult1 = AddVecFx32Out_02047f98Value(&delta, &portResult0);
                        VecFx32 rejA = ComputeVectorRejection_02040aecValue(&portResult1, ownAxis);
#endif
#if defined(__MWERKS__)
                        VecFx32 rejB = ComputeVectorRejection_02040aecValue(&AddVecFx32Out_02047f98Value(&delta, halves[other]), ownAxis);
#else
                        portResult2 = AddVecFx32Out_02047f98Value(&delta, halves[other]);
                        VecFx32 rejB = ComputeVectorRejection_02040aecValue(&portResult2, ownAxis);
#endif

                        if (VEC_Mag_01ff9f28(&rejA) < VEC_Mag_01ff9f28(&rejB)) {
                            axis = NormalizeVectorOut_0204840cValue(&rejA);
                        } else {
                            axis = NormalizeVectorOut_0204840cValue(&rejB);
                        }
                        extent = cylinder->radius;
                    } else {
                        VecFx32 unitSide = NormalizeVectorOut_0204840cValue(&side);
                        VecFx32 perp = CrossProductOut_02048438Value(&unitSide, ownAxis);
                        fx32 dist = VEC_DotProduct_01ff9e6c(&unitSide, &delta);
                        fx32 otherExtent = AbsDotProduct_0204a96c(halves[other], &unitSide);
                        fx32 gap = func_02047dac(dist) - otherExtent;

                        if (gap < 0) {
                            gap = 0;
                        } else if (gap > cylinder->radius) {
                            gap = cylinder->radius;
                        }
                        if (isCapsule || i == 1) {
                            BlendVectorsBySqrtComplementPositive_02048bbc(&unitSide, &perp, FX_Div_01ff9c84(gap * -func_02048ad8(dist), cylinder->radius), &axis);
                            extent = cylinder->radius + AbsDotProduct_0204a96c(&halfB, &axis);
                        } else {
                            CollisionDisc disc;

                            disc.radius = cylinder->radius;
                            disc.normal = dirB;
#if defined(__MWERKS__)
                            func_0204970c(&delta, &disc, &func_02048bd0Value(&data_02053438, &dirA), &unitSide, &perp, velocity, gap, -func_02048ad8(dist), &axis);
#else
                            portResult3 = func_02048bd0Value(&data_02053438, &dirA);
                            func_0204970c(&delta, &disc, &portResult3, &unitSide, &perp, velocity, gap, -func_02048ad8(dist), &axis);
#endif
                            extent = ComputeDirectionalExtent_0203d718(cylinder, &dirB, halfLengthB * 2, &axis);
                        }
                    }
                    if (!func_02047d5c(extent + AbsDotProduct_0204a96c(&halfA, &axis), &delta, &axis, (u8)2, velocity, &result, NULL)) {
                        return FALSE;
                    }
                }
            }
            if (isCapsule) {
                u8 a;
                u8 j;

                for (a = 0; a < 2; a++) {
                    VecFx32 pointA = (a == 0) ? segment->start : segment->end;

                    for (j = 0; j < 2; j++) {
                        VecFx32 pointB = (j == 0) ? cylinder->start : cylinder->end;
                        VecFx32 diff = SubtractVecFx32Out_02047d2cValue(&pointA, &pointB);
                        VecFx32 rej = ComputeVectorRejection_02040aecValue(&diff, &dir);
                        fx32 dist = VEC_Mag_01ff9f28(&rej);
                        fx32 ratio = dist < cylinder->radius ? FX_Div_01ff9c84(dist, cylinder->radius) : 0x1000;
                        fx32 height = ratio < 0x1000 ? ComputeOneMinusSquareFraction_02049d6c(ratio) : 0;
                        VecFx32 outward = dist > 0x10 ? func_02048c10Value(&rej, dist) : data_02053438;
                        s32 sign = func_02048ad8(VEC_DotProduct_01ff9e6c(&dir, &diff));

                        axis = func_02048b30Value(&outward, ratio);
                        if (height != 0) {
                            MultAddOut_02048c48(&axis, sign * height, &dir, &axis);
                        }
                        if ((a == 0 ? -1 : 1) * VEC_DotProduct_01ff9e6c(&axis, &segment->direction) < 0 &&
                            (j == 0 ? -1 : 1) * VEC_DotProduct_01ff9e6c(&axis, &cylinder->direction) > 0) {
                            func_01ff9f88(&axis, &axis);
                            if (!func_02047d5c(cylinder->radius, &diff, &axis, (u8)2, velocity, &result, NULL)) {
                                return FALSE;
                            }
                        }
                    }
                }
            } else {
                fx32 extent;

                axis = dirB;
                extent = AbsDotProduct_0204a96c(&halfA, &axis);
                if (!func_02047d5c(extent + halfLengthB, &delta, &axis, (u8)0, velocity, &result, NULL)) {
                    return FALSE;
                }
            }
        }
        return func_0204792c(&result, contact, flags, velocity);
    }
}

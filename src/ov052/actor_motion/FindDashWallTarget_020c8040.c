#include "nitro/types.h"
#include "nitro/fx.h"

typedef struct {
    s32 minX, minY, minZ;
    s32 maxX, maxY, maxZ;
} Box;

typedef struct {
    VecFx32 *data;
    Box bounds;
    s32 kind;
} CollisionShape;

typedef struct {
    CollisionShape shape;
    VecFx32 delta;
    Box sweptBounds;
} SweptShape;

typedef struct {
    u8 data[0x40];
} BoxStorage;

typedef struct {
    u8 data[0x28];
} SegmentStorage;

typedef struct {
    u8 pad_00[0x14];
    s16 normalX;
    s16 normalY;
    s16 normalZ;
    u8 pad_1a[0x50 - 0x1a];
    VecFx32 boundsMin;
    VecFx32 center;
    VecFx32 boundsMax;
    u8 pad_74[0x80 - 0x74];
    u8 meshIndices[4];
} WallSurface;

typedef struct {
    WallSurface *surface;
    int kind;
    int pad_08;
} ContactHit;

typedef struct {
    ContactHit hits[16];
    VecFx32 normals[16];
    u8 count;
    u8 pad_181[0x1a4 - 0x181];
} QueryWorkspace;

typedef struct {
    void (*func)(void);
    void *arg;
} QueryCallback;

typedef struct {
    u32 words[0x14];
    QueryCallback callback;
    u32 tail[2];
} CollisionQuery;

typedef struct {
    u32 words[0x2e];
} CollisionHit;

typedef struct {
    VecFx32 target;
    CollisionHit hit;
    int timer;
    u16 angle;
} DashState;

typedef struct Actor Actor;
typedef int (*StateGetter)(Actor *actor);
typedef VecFx32 *(*OriginGetter)(Actor *actor);

struct Actor {
    u8 pad_0000[0xbc];
    VecFx32 origin;
    u8 pad_00c8[0x1dc - 0xc8];
    int state;
    u8 pad_01e0[0x224 - 0x1e0];
    OriginGetter getOrigin;
    u8 pad_0228[4];
    StateGetter getState;
    void *object;
    u32 bodyFlags;
    u8 pad_0238[0x9b4 - 0x238];
    u8 player;
    u8 pad_09b5[0xa54 - 0x9b5];
    DashState dash;
};

extern s16 data_0205356c[];
extern const VecFx32 data_02053438;
extern void *func_ov001_0206db78(int player);
extern VecFx32 *func_ov052_020ceb54(Actor *actor);
extern BOOL func_ov021_020a7504(void *unit);
extern int func_ov021_020a7544(void *unit);
extern u16 GetLinkedAngleOffset_020ceb7c(Actor *actor);
extern void MTX_RotY33_01ff923c(MtxFx33 *mtx, fx32 sinVal, fx32 cosVal);
#if defined(__MWERKS__)
extern void RotateOffsetAroundY_020a9160(VecFx32 *out, const VecFx32 *origin, u16 angle, const VecFx32 *offset);
#define RotateOffsetAroundY_020a9160Narrow RotateOffsetAroundY_020a9160
#else
extern void RotateOffsetAroundY_020a9160(VecFx32 *out, const VecFx32 *origin, int angle, const VecFx32 *offset);
/* The conversions the CodeWarrior prototype makes at each call. */
#define RotateOffsetAroundY_020a9160Narrow(a0, a1, a2, a3) RotateOffsetAroundY_020a9160(a0, a1, (u16)(a2), a3)
#endif
extern void InitBoxShape_0203ad54(CollisionShape *shape, BoxStorage *storage, const VecFx32 *center, const VecFx32 *halfExtents, const MtxFx33 *rotation);
extern void OffsetBoxByDelta_0203ac70(const Box *src, Box *dst, const VecFx32 *delta);
extern void CollisionQuery_Init_02034c74(CollisionQuery *query, u16 id, void *actor, u8 kind, u8 unk3C, u8 unk3D, void *shape, QueryWorkspace *workspace, void *filter);
extern CollisionHit *SweepWorldCollision_020364a0(CollisionQuery *query);
extern void func_ov021_020a9474(void);
extern void *GetWorldMeshNamedEntry_0203625c(int index);
extern BOOL func_ov001_020681e8(void *entry, u32 kind);
extern void VEC_Subtract_01ff9e3c(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);
extern u16 FixedPointAtan2_020062bc(fx32 y, fx32 x);
extern void VEC_MultAdd_01ffa09c(fx32 scale, const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern fx32 func_01ffaff4(const VecFx32 *src, VecFx32 *dst);
extern void func_0203adcc(CollisionShape *out, SegmentStorage *storage, const VecFx32 *start, const VecFx32 *end, const VecFx32 *axis, fx32 length);

static inline int GetActorState(Actor *actor)
{
    if (actor->getState != NULL) {
        return actor->getState(actor);
    }
    return actor->state;
}

BOOL FindDashWallTarget_020c8040(Actor *actor)
{
    CollisionQuery sweep;
    QueryWorkspace workspace;
    SweptShape shapeCopy;
    SweptShape swept;
    CollisionQuery query;
    CollisionQuery dropQuery;
    VecFx32 pos;
    VecFx32 facing;
    SegmentStorage segment;
    CollisionShape segmentShape;
    VecFx32 end;
    VecFx32 start;
    VecFx32 wallPos;
    VecFx32 normal;
    BoxStorage box;
    VecFx32 center;
    VecFx32 halfExtents;
    VecFx32 delta;
    MtxFx33 rotation;
    VecFx32 offset;
    VecFx32 surfaceNormal;
    CollisionShape segmentResult;
    VecFx32 diff;
    VecFx32 axis;
    VecFx32 base;
    QueryCallback callback;
    DashState *dash;
    CollisionHit *hit;
    BOOL found;
    void *unit = func_ov001_0206db78(actor->player);
    u32 ready;
    int angle;

    dash = &actor->dash;
    ready = TRUE;
    if (dash->timer > 0) {
        return FALSE;
    }
    if (GetActorState(actor) == 4 || GetActorState(actor) == 2) {
        return FALSE;
    }
    pos = *func_ov052_020ceb54(actor);
    facing.z = 0;
    facing.y = 0;
    facing.x = 0;
    if (actor->bodyFlags & 4) {
        ready = actor->bodyFlags & 2;
    }
    if (ready && func_ov021_020a7504(unit)) {
        int heading = func_ov021_020a7544(unit);
        facing.x = -data_0205356c[heading >> 4];
        facing.z = -data_0205356c[(0x400 - (heading >> 4)) & 0xfff];
        angle = (u16)(GetLinkedAngleOffset_020ceb7c(actor) - 0x8000);
        MTX_RotY33_01ff923c(&rotation, -data_0205356c[angle >> 4], -data_0205356c[(0x400 - (angle >> 4)) & 0xfff]);
        center.x = 0;
        center.y = 0;
        center.z = 0x800;
        RotateOffsetAroundY_020a9160Narrow(&center, actor->getOrigin != NULL ? actor->getOrigin(actor) : &actor->origin, angle, &center);
        delta.x = 0;
        delta.y = 0;
        delta.z = 0xb33;
        RotateOffsetAroundY_020a9160Narrow(&delta, &data_02053438, angle, &delta);
        halfExtents.x = 0x900;
        halfExtents.y = 0x666;
        halfExtents.z = 0x333;
        InitBoxShape_0203ad54(&swept.shape, &box, &center, &halfExtents, &rotation);
        swept.delta = delta;
        OffsetBoxByDelta_0203ac70(&swept.shape.bounds, &swept.sweptBounds, &swept.delta);
        shapeCopy = swept;
        CollisionQuery_Init_02034c74(&query, 0, actor->object, 2, 1, 1, &shapeCopy, &workspace, NULL);
        sweep = query;
        callback.func = func_ov021_020a9474;
        callback.arg = actor->object;
        sweep.callback = callback;
        hit = SweepWorldCollision_020364a0(&sweep);
        if (hit == NULL) {
            return FALSE;
        }
        found = FALSE;
        {
            int i;
            QueryWorkspace *contacts = &workspace;
            for (i = 0; i < contacts->count; i++) {
                ContactHit *contact = &contacts->hits[i];
                if (contact->kind == 2) {
                    int j;
                    WallSurface *surface = contact->surface;
                    for (j = 0; j < 4; j++) {
                        void *mesh = GetWorldMeshNamedEntry_0203625c(surface->meshIndices[j]);
                        if (mesh != NULL && func_ov001_020681e8(mesh, 7)) {
                            fx32 top;
                            fx32 maxY;
                            surfaceNormal.x = surface->normalX;
                            surfaceNormal.y = surface->normalY;
                            surfaceNormal.z = surface->normalZ;
                            normal = surfaceNormal;
                            wallPos.x = (surface->boundsMin.x + surface->boundsMax.x) / 2;
                            wallPos.z = (surface->boundsMin.z + surface->boundsMax.z) / 2;
                            maxY = surface->boundsMax.y;
                            top = surface->boundsMin.y;
                            if (top <= maxY) {
                                top = maxY;
                            }
                            wallPos.y = top - 0x1b33;
                            VEC_Subtract_01ff9e3c(&pos, &wallPos, &offset);
                            if (VEC_DotProduct_01ff9e6c(&normal, &offset) > 0x800 && VEC_DotProduct_01ff9e6c(&facing, &offset) < -0x800) {
                                if (wallPos.y > pos.y) {
                                    wallPos.y = pos.y;
                                }
                                found = TRUE;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if (!found) {
            return FALSE;
        }
        dash->angle = FixedPointAtan2_020062bc(normal.x, normal.z);
        normal.y = 0;
        VEC_MultAdd_01ffa09c(0x59a, &normal, &wallPos, &wallPos);
        dash->hit = *hit;
        base = pos;
        start = base;
        end = base;
        end.y = pos.y + 0xc00;
        start.y = -0x14000;
        VEC_Subtract_01ff9e3c(&start, &end, &diff);
        axis = diff;
        func_0203adcc(&segmentResult, &segment, &end, &start, &axis, func_01ffaff4(&axis, &axis));
        segmentShape = segmentResult;
        CollisionQuery_Init_02034c74(&dropQuery, 0, actor->object, 1, 1, 0, &segmentShape, &workspace, NULL);
        sweep = dropQuery;
        if (SweepWorldCollision_020364a0(&sweep) == NULL) {
            return FALSE;
        }
        {
            fx32 y = segmentShape.data[1].y;
            if (actor->bodyFlags & 4) {
                y += 0x580;
            }
            for (; y < wallPos.y; y += 0x580) {
            }
            wallPos.y = y;
            dash->target = wallPos;
            return TRUE;
        }
    }
    return FALSE;
}

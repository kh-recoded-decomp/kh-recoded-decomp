#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct GroupMemberWork {
    s16 state;
    s8 groupIndex;
    s8 slotIndex;
    s16 leaderLink;
    u8 pad_06[0x1E];
    VecFx32 moveDelta;
    s32 unk_30;
} GroupMemberWork;

typedef struct GroupObject {
    u8 pad_00[0x4];
    void *world;
    u8 pad_08[0x30];
    VecFx32 position;
    u8 pad_44[0xA8];
    GroupMemberWork *work;
} GroupObject;

typedef struct ObjectGroup {
    u32 firstMember : 9;
    u32 leaderIndex : 9;
    u32 unk_00_18 : 14;
    u32 unk_04_0 : 16;
    u32 memberTotal : 8;
    u32 arrivedCount : 8;
    u32 isFinished : 1;
    u32 unk_08_1 : 2;
    u32 isFalling : 1;
    u32 isAnchored : 1;
    u32 unk_08_5 : 27;
    u16 memberCount : 8;
    u16 unk_0C_8 : 2;
    u16 cueSoundPlayed : 1;
    u16 unk_0C_11 : 5;
    u8 pad_0E[0x1A];
    u32 settleTimer;
    u8 pad_2C[0xC];
    VecFx32 memberOffsets[20];
    VecFx32 center;
    VecFx32 velocity;
} ObjectGroup;

extern const VecFx32 gZeroVecFx32;

extern GroupMemberWork *GetGroupMemberWork(GroupObject *object);
extern ObjectGroup *GetObjectGroup(GroupObject *object);
extern GroupObject *GetEntryPoolObjectAtIndex(void *world, int index);
extern void InitGroupFormation(GroupObject *object);
extern void SpawnSoundSlot(int bank, int soundId, VecFx32 *position, int flags);
extern void AdvanceGroupSettleCounter(GroupObject *object);
extern BOOL PushGroupFromPlayer(GroupObject *object);
extern int GetRemainingRowSpan(GroupObject *object);
/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern VecFx32 StepTowardGroundTarget(GroupObject *object, ObjectGroup *group, GroupMemberWork *work, VecFx32 *offset, VecFx32 *position);
#define StepTowardGroundTargetValue StepTowardGroundTarget
#else
extern void StepTowardGroundTarget(VecFx32 *out, GroupObject *object, ObjectGroup *group, GroupMemberWork *work, VecFx32 *offset, VecFx32 *position);
static inline VecFx32 StepTowardGroundTargetValue(GroupObject *object, ObjectGroup *group, GroupMemberWork *work, VecFx32 *offset, VecFx32 *position)
{
    VecFx32 out;

    StepTowardGroundTarget(&out, object, group, work, offset, position);
    return out;
}
#endif
extern BOOL SnapPositionToGround(VecFx32 *position, VecFx32 *velocity, VecFx32 *out, fx32 radius);
extern void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *out);
extern void SteerMemberToFormationSlot(GroupObject *object, s32 *mask);
extern BOOL TurnTowardOpenDirection(GroupObject *object, VecFx32 *position, fx32 radius);
extern void ComputeGroupHopVelocity(void *world, int groupIndex, int slotIndex, VecFx32 *out);
extern BOOL UpdateHopWithSpeedRamp(void *world, int groupIndex, GroupMemberWork *work, VecFx32 *position, VecFx32 *velocity, fx32 radius, VecFx32 *delta, BOOL *landed);
extern BOOL HasPendingNibbleChange(ObjectGroup *group);
extern void *GetManagedActorPosition(int index);
extern BOOL ComputePushTowardTarget(void *target, VecFx32 *center, s32 *phase, VecFx32 *push);
extern void RollGroupAndSteerMember(GroupObject *object, const VecFx32 *delta);
extern void MoveGroupObjectAndSyncActor(GroupObject *object, VecFx32 *delta);

int UpdateGroupMember(GroupObject *object)
{
    GroupMemberWork *work = GetGroupMemberWork(object);
    ObjectGroup *group = GetObjectGroup(object);
    VecFx32 position = group->center;
    GroupObject *leader = GetEntryPoolObjectAtIndex(object->world, group->leaderIndex);

    if (object->work->leaderLink == -1) {
        position.y -= 0x1b33;
    }
    switch (work->state) {
    case 0:
        if (object->work->leaderLink == -1) {
            InitGroupFormation(object);
        }
        if (group->isAnchored) {
            object->work->state = 8;
        } else {
            object->work->state = 10;
        }
        break;
    case 8:
        if (group->arrivedCount == group->memberTotal) {
            object->work->state = 9;
            work->moveDelta = gZeroVecFx32;
            if (!group->cueSoundPlayed) {
                SpawnSoundSlot(0xf8, 7, &object->position, 0);
                group->cueSoundPlayed = 1;
            }
        } else if (work->leaderLink == -1) {
            if (group->arrivedCount != group->memberTotal) {
                AdvanceGroupSettleCounter(object);
            }
            if (PushGroupFromPlayer(object)) {
                work->moveDelta = group->velocity;
                group->arrivedCount = 1;
            } else {
                work->moveDelta = group->velocity;
            }
        } else {
            VecFx32 offset = group->memberOffsets[GetRemainingRowSpan(object)];
            work->moveDelta = StepTowardGroundTargetValue(object, group, work, &offset, &object->position);
        }
        break;
    case 9:
        if (object->work->leaderLink == -1) {
            group->velocity.z = 0;
            group->velocity.x = 0;
            group->velocity.y -= 0x1ad;
            if (SnapPositionToGround(&position, &group->velocity, &group->velocity, 0x1b33)) {
                object->work->state = 10;
                SpawnSoundSlot(0xf8, 5, &object->position, 0);
            }
            VEC_Add(&group->center, &group->velocity, &group->center);
        } else {
            object->work->state = leader->work->state;
        }
        {
            s32 mask = 0x3f;
            SteerMemberToFormationSlot(object, &mask);
        }
        break;
    case 10:
        if (object->work->leaderLink == -1) {
            group->isFalling = 1;
            group->isAnchored = 0;
            if (TurnTowardOpenDirection(object, &position, 0x1b33)) {
                ComputeGroupHopVelocity(object->world, work->groupIndex, work->slotIndex, &group->velocity);
                object->work->state = 11;
            }
        } else {
            object->work->state = 11;
        }
        RollGroupAndSteerMember(object, &gZeroVecFx32);
        break;
    case 11:
        if (object->work->leaderLink == -1) {
            BOOL landed = 0;
            VecFx32 delta = gZeroVecFx32;
            BOOL reached = UpdateHopWithSpeedRamp(object->world, work->groupIndex, work, &position, &group->velocity, 0x1b33, &delta, &landed);

            if (landed) {
                object->work->state = 10;
            }
            VEC_Add(&group->center, &delta, &group->center);
            if (reached) {
                if (HasPendingNibbleChange(group)) {
                    object->work->state = 12;
                    group->isFalling = 0;
                    group->settleTimer = 0;
                    group->isAnchored = 1;
                    work->unk_30 = 0;
                    SpawnSoundSlot(0xf8, 4, &object->position, 0);
                }
            } else if (group->center.y < 0) {
                work->state = 8;
            }
            RollGroupAndSteerMember(object, &delta);
        } else {
            object->work->state = leader->work->state;
            RollGroupAndSteerMember(object, &gZeroVecFx32);
        }
        break;
    case 12:
        if (object->work->leaderLink == -1) {
            if (group->settleTimer < 4) {
                VecFx32 push;
                if (ComputePushTowardTarget(GetManagedActorPosition(0), &group->center, &work->unk_30, &push)) {
                    group->settleTimer += 0x89;
                }
                group->velocity = gZeroVecFx32;
                VEC_Add(&group->center, &push, &group->center);
            } else {
                group->isFinished = 1;
            }
        }
        RollGroupAndSteerMember(object, &gZeroVecFx32);
        break;
    }
    MoveGroupObjectAndSyncActor(object, &work->moveDelta);
    return 0;
}

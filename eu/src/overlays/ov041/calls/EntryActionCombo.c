#include "nitro/types.h"
#include "nitro/fx.h"

typedef float f32;
#include "src/overlays/ov041/StageEntryRender.h"

/* A whole frame count as fx32, rounded half away from zero (converted once, after the rounding). */
#define FRAME_TO_FX32(x) ((fx32)((x) > 0 ? (f32)((x) << FX32_SHIFT) + 0.5f : (f32)((x) << FX32_SHIFT) - 0.5f))

#define COMBO_ATTACK 10 /* runs one of the follow-up attacks */
#define COMBO_HIT 100
#define COMBO_FINISHER 3
#define COMBO_FOLLOW_UP 1 /* the action that may follow the combo */

extern StageEntryAction *GetEntryAction(StageEntry *entry);
extern int GetEntryAnimationFrame(StageEntry *entry);
extern void GetPositionAboveGround(VecFx32 *position, StageEntry *entry);
extern StageResourceItem *SpawnStageItem(StageEntry *owner, int category, u8 index, u8 animation,
                                         const VecFx32 *position, BOOL persistent);
extern void PlayStageSound(int seqArcNo, int index, BOOL checked);
extern s32 GetHudLabelId(int labelIndex);
extern void ShowFieldMessageLine_02072ad0(int kind, ...);
extern int NextSharedRandom16Scaled(unsigned int range);
extern void ChooseEntryMainTarget(StageEntry *entry);
extern void FinishEntryAction(StageEntry *entry);
extern void SetSceneEntryAnimation(StageEntry *entry, int animation, int blend, int reset);
extern void GetEntryMoveEnds(StageEntry *entry, VecFx32 *start, VecFx32 *end, BOOL toTarget);
extern void AimEntryPathModel(StageEntry *entry, const VecFx32 *start, const VecFx32 *end, BOOL reverse,
                              const fx32 *scale);
extern BOOL MoveEntryAlongPath(StageEntry *entry, fx32 delta);
extern BOOL IsStageEntryFrozen(StageEntry *entry);
extern void ComputeEntryHit(StageEntry *entry, StageEntryHit *hit);
extern void ForEachActionTarget(StageEntry *entry, int seqArcNo, int soundIndex);
extern void StartSceneFadeIn(fx32 duration);
extern void MI_Copy48B(const void *src, void *dest);
extern u8 CountActiveStageEntries(BOOL primary);
extern BOOL MatchesEitherSlotId(StageEntry *entry, int animation);
extern u32 IsEntryFlag2Set(StageEntry *entry);
extern void ClearEntryActionState(StageEntry *entry);
extern void SetStageActorFrame(StageEntry *entry, fx32 frame);
extern void SetAnimationFrameIfChanged(StageEntry *entry, int frame);
extern void HandleTimedPressWindow(StageEntry *entry, int animation, fx32 hitFrame);
extern void ReleaseEntryStatusItem(u8 entryIndex);
extern void GetStrikePosition(VecFx32 *out, StageEntry *attacker, StageEntry *target, StageEntryAction *action);
extern void StartStagePanelTransition(const VecFx32 *target, fx32 distance, fx32 duration);
extern void FinishStagePanelTransition(fx32 duration);
extern BOOL HasEntryWithClearState(BOOL enemies);

static inline void PlayAttackVoice(StageEntry *entry)
{
    int pick = NextSharedRandom16Scaled((u16)2000) / 1000;

    PlayStageSound(gAttackVoices[0xff - entry->kind][pick].seqArc, gAttackVoices[0xff - entry->kind][pick].index, TRUE);
}

/*
 * Action handler for an attack combo: the attacker runs at the main target with the first attack while the
 * panel moves toward the strike position, and each hit plays its kind's hit sound. While A keeps being pressed in
 * time another attack follows (a random one, or the finisher for the last of the action's maxRepeats hits); when
 * the press panel stayed lit the entry's follow-up action (actions[1]) may take over by its chance. Afterwards the
 * attacker walks back, the panel returns and the action ends.
 */
void EntryActionCombo(u8 entryIndex)
{
    int frame;
    StageWork *work = gMovieContextState->stageWork;
    StageEntry *entry = &work->entries[entryIndex];
    StageEntryAction *action = GetEntryAction(entry);
    BOOL again = FALSE;

    int seqArc;
    int sound;
    fx32 distance;
    fx32 reach;
    VecFx32 start;
    VecFx32 end;
    VecFx32 strike;
    VecFx32 from;
    VecFx32 to;
    VecFx32 backStart;
    VecFx32 backEnd;

    frame = GetEntryAnimationFrame(entry);
    HandleTimedPressWindow(entry, action->comboAnimations[gStageEntryRenderCapturePrefix.comboStage],
                           FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix.comboStage]));
    switch (entry->stateStep) {
    case 0:
        gStageEntryRenderCapturePrefix.comboStage = 0;
        gStageEntryRenderCapturePrefix.comboHit = 1;
        ReleaseEntryStatusItem(entry->index);
        gStageEntryRenderCapturePrefix.comboLength = action->maxRepeats - 1;
        entry->stateStep++;
    case 1:
        ChooseEntryMainTarget(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = COMBO_HIT + 3;
            again = TRUE;
            break;
        }
        SetSceneEntryAnimation(entry, action->comboAnimations[gStageEntryRenderCapturePrefix.comboStage], 1, 1);
        frame = GetEntryAnimationFrame(entry);
        GetEntryMoveEnds(entry, &start, &end, TRUE);
        AimEntryPathModel(entry, &start, &end, TRUE, NULL);
        GetStrikePosition(&strike, entry, &work->entries[entry->mainTarget], action);
        if (!(work->flags & STAGE_WORK_PANEL_MOVING)) {
            switch (work->shadowHeightIndex) {
            case 0:
                distance = 0x15 << 14;
                break;
            case 1:
                distance = 0x15 << 14;
                break;
            case 2:
                distance = 0x55000;
                break;
            case 3:
                distance = 0x55000;
                break;
            }
        } else {
            distance = 0x19 << 14;
        }
        StartStagePanelTransition(&strike, distance, 5 * FX32_ONE);
        PlayAttackVoice(entry);
        entry->stateStep++;
    case 2:
        MoveEntryAlongPath(entry, work->frameStep);
        if (frame < FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix.comboStage])) {
            break;
        }
        entry->stateStep = COMBO_HIT;
        again = TRUE;
        break;
    case COMBO_ATTACK:
        ChooseEntryMainTarget(entry);
        if (entry->mainTarget == entry->index) {
            entry->stateStep = COMBO_HIT + 3;
            again = TRUE;
            break;
        }
        SetSceneEntryAnimation(entry, action->comboAnimations[gStageEntryRenderCapturePrefix.comboStage], 1, 1);
        frame = GetEntryAnimationFrame(entry);
        switch (gStageEntryRenderCapturePrefix.comboStage) {
        case 1:
            switch (action->comboStyle) {
            case 0:
                reach = 0x12 << 10;
                break;
            case 1:
                reach = 3 * FX32_ONE;
                break;
            case 2:
                reach = 3 * FX32_ONE;
                break;
            }
            break;
        case 2:
            switch (action->comboStyle) {
            case 0:
                reach = 3 * FX32_ONE;
                break;
            case 1:
                reach = 6 << 10;
                break;
            case 2:
                reach = 6 << 10;
                break;
            }
            break;
        case COMBO_FINISHER:
            switch (action->comboStyle) {
            case 0:
                reach = 6 << 10;
                break;
            case 1:
                reach = 0x12 << 10;
                break;
            case 2:
                reach = 0x12 << 10;
                break;
            }
            break;
        }
        GetEntryMoveEnds(entry, &from, &to, FALSE);
        AimEntryPathModel(entry, &from, &to, FALSE, &reach);
        if (gStageEntryRenderCapturePrefix.comboStage == COMBO_FINISHER) {
            PlayStageSound(gAttackVoices[0xff - entry->kind][2].seqArc, gAttackVoices[0xff - entry->kind][2].index,
                           TRUE);
        } else {
            PlayAttackVoice(entry);
        }
        entry->stateStep++;
    case COMBO_ATTACK + 1:
        entry->stateStep++;
    case COMBO_ATTACK + 2:
        MoveEntryAlongPath(entry, work->frameStep);
        if (frame < FRAME_TO_FX32(action->comboEndFrames[gStageEntryRenderCapturePrefix.comboStage])) {
            break;
        }
        entry->stateStep = COMBO_HIT;
        again = TRUE;
        break;
    case COMBO_HIT:
        switch (entry->kind) {
        case 0xff:
            seqArc = work->weapon.seqArc;
            switch (gStageEntryRenderCapturePrefix.comboStage) {
            case 0:
                sound = 0;
                break;
            case 1:
                sound = 1;
                break;
            case 2:
                sound = 2;
                break;
            case COMBO_FINISHER:
                sound = 4;
                break;
            }
            break;
        case 0xfe:
            seqArc = 0x1a0;
            switch (gStageEntryRenderCapturePrefix.comboStage) {
            case 0:
                sound = 8;
                break;
            case 1:
                sound = 8;
                break;
            case 2:
                sound = 8;
                break;
            case COMBO_FINISHER:
                sound = 10;
                break;
            }
            break;
        case 0xfd:
            seqArc = 0x1a0;
            switch (gStageEntryRenderCapturePrefix.comboStage) {
            case 0:
                sound = 0xb;
                break;
            case 1:
                sound = 0xb;
                break;
            case 2:
                sound = 0xb;
                break;
            case COMBO_FINISHER:
                sound = 0xd;
                break;
            }
            break;
        }
        ComputeEntryHit(entry, &entry->hit);
        if (gStageEntryRenderCapturePrefix.comboHit == gStageEntryRenderCapturePrefix.comboLength + 1 &&
            (entry->flags & STAGE_ENTRY_PRESS_PANEL)) {
            entry->flags |= STAGE_ENTRY_COMBO_FINISHED;
        }
        ForEachActionTarget(entry, seqArc, sound);
        if ((entry->flags & STAGE_ENTRY_PRESSED_ATTACK) && !(entry->flags & STAGE_ENTRY_MISSED)) {
            StartSceneFadeIn(10 * FX32_ONE);
        }
        entry->stateStep++;
    case COMBO_HIT + 1:
        if (IsStageEntryFrozen(entry)) {
            break;
        }
        if (gStageEntryRenderCapturePrefix.comboHit <= gStageEntryRenderCapturePrefix.comboLength &&
            (entry->flags & STAGE_ENTRY_PRESSED_ATTACK) && CountActiveStageEntries(FALSE) != 0 &&
            !(entry->flags & STAGE_ENTRY_MISSED)) {
            entry->flags &= ~STAGE_ENTRY_PRESSED_ATTACK;
            if (work->entries[entry->mainTarget].state != STAGE_ENTRY_OUT) {
                if (gStageEntryRenderCapturePrefix.comboHit == gStageEntryRenderCapturePrefix.comboLength) {
                    gStageEntryRenderCapturePrefix.comboStage = COMBO_FINISHER;
                } else if (gStageEntryRenderCapturePrefix.comboHit < gStageEntryRenderCapturePrefix.comboLength) {
                    gStageEntryRenderCapturePrefix.comboStage = NextSharedRandom16Scaled((u16)2) + 1;
                }
            } else {
                gStageEntryRenderCapturePrefix.comboStage = 0;
            }
            gStageEntryRenderCapturePrefix.comboHit++;
        } else {
            gStageEntryRenderCapturePrefix.comboHit = 0;
        }
        if ((entry->flags & STAGE_ENTRY_PRESS_PANEL) && !(entry->flags & STAGE_ENTRY_MISSED) &&
            HasEntryWithClearState(entry->flags & STAGE_ENTRY_ENEMY) &&
            (u32)NextSharedRandom16Scaled((u16)1000) < entry->actions[COMBO_FOLLOW_UP].chance) {
            switch (entry->kind) {
            case 0xfd:
            case 0xfe:
            case 0xff:
                entry->stateStep = 0;
                entry->actionIndex = COMBO_FOLLOW_UP;
                ClearEntryActionState(entry);
                FinishStagePanelTransition(5 * FX32_ONE);
                SetSceneEntryAnimation(entry, entry->idleAnimation, 1, 0);
                return;
            }
        }
        entry->stateStep++;
    case COMBO_HIT + 2:
        if (MatchesEitherSlotId(entry, action->comboAnimations[0])) {
            if ((gStageEntryRenderCapturePrefix.comboHit == 0 || gStageEntryRenderCapturePrefix.comboHit == gStageEntryRenderCapturePrefix.comboLength) &&
                frame < FRAME_TO_FX32(action->comboRecoverFrame)) {
                break;
            }
        } else if (IsEntryFlag2Set(entry)) {
            MoveEntryAlongPath(entry, work->frameStep);
            break;
        }
        if (gStageEntryRenderCapturePrefix.comboHit != 0) {
            ClearEntryActionState(entry);
            if (gStageEntryRenderCapturePrefix.comboStage == 0) {
                entry->stateStep = 1;
                entry->mainTarget = entry->index;
            } else {
                entry->stateStep = COMBO_ATTACK;
            }
            again = TRUE;
            break;
        }
        entry->stateStep++;
    case COMBO_HIT + 3:
        if (!MatchesEitherSlotId(entry, action->comboAnimations[0])) {
            SetSceneEntryAnimation(entry, action->comboAnimations[0], 0, 0);
            SetStageActorFrame(entry, FRAME_TO_FX32(action->comboRecoverFrame));
        } else {
            SetAnimationFrameIfChanged(entry, frame);
        }
        GetEntryAnimationFrame(entry);
        GetEntryMoveEnds(entry, &backStart, &backEnd, FALSE);
        AimEntryPathModel(entry, &backStart, &backEnd, FALSE, NULL);
        FinishStagePanelTransition(5 * FX32_ONE);
        entry->stateStep++;
    case COMBO_HIT + 4:
        MoveEntryAlongPath(entry, work->frameStep);
        if (IsEntryFlag2Set(entry)) {
            break;
        }
        entry->stateStep++;
    case COMBO_HIT + 5:
        FinishEntryAction(entry);
        break;
    }
    if (again) {
        EntryActionCombo(entryIndex);
    }
}

#include "nitro/types.h"

extern unsigned int gMovieContextState;
extern unsigned int DrawVisibleSceneSlots(void);
extern unsigned int RunFlaggedEventCallbacks(void);
/* FieldScene_DrawHookNoop returns the value it is given. Here its result is unused, and the ROM
   calls it with r0 still holding the flag the caller has just tested (0x10): CodeWarrior
   keeps the bare call, other compilers pass the flag. */
#if defined(__MWERKS__)
extern unsigned int FieldScene_DrawHookNoop(void);
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop()
#else
extern unsigned int FieldScene_DrawHookNoop(unsigned int value);
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop(0x10)
#endif
extern unsigned int UpdateActorSlotsAndBillboards(void);
#if defined(__MWERKS__)
extern unsigned int func_020bd2a4(void);
#else
/* The address is overlay 41's; only called while its phase flag is set. */
extern void DrawStageItems(void);
#define func_020bd2a4 DrawStageItems
#endif
extern unsigned int GetManagedActorCount(void);
extern unsigned int UpdateActiveSubModeCamera(int);
extern unsigned int GetOverlay41PhaseActiveFlag(void);
extern unsigned int DrawMovieSceneIfVisible(void);
extern unsigned int DrawAreaRewardModel(void);

void DispatchSceneDrawCallbacks(void)
{
    int work;
    u32 active;
    int blocked;

    work = gMovieContextState;
    if ((*(u16 *)(gMovieContextState + 0x24) & 0x80) != 0) {
        UpdateActiveSubModeCamera(1);
    }
    if ((*(u16 *)(work + 0x22) & 1) != 0) {
        DrawVisibleSceneSlots();
    }
    if ((*(u16 *)(work + 0x22) & 4) != 0) {
        DrawMovieSceneIfVisible();
    }
    active = GetManagedActorCount();
    if (((0 < (int)active) &&
         (blocked = GetOverlay41PhaseActiveFlag(), blocked == 0)) &&
        ((*(u16 *)(work + 0x22) & 8) != 0)) {
        RunFlaggedEventCallbacks();
    }
    if ((*(u16 *)(work + 0x22) & 0x40) != 0) {
        UpdateActorSlotsAndBillboards();
    }
    if ((*(u16 *)(work + 0x22) & 0x10) != 0) {
        FieldScene_DrawHookNoopNoArg();
    }
    blocked = GetOverlay41PhaseActiveFlag();
    if (blocked != 0) {
        func_020bd2a4();
    }
    if ((*(u16 *)(work + 0x22) & 0x100) != 0) {
        DrawAreaRewardModel();
    }
}

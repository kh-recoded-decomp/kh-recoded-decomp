#include "nitro/types.h"

extern void UpdateActiveSubModeCamera(s32 flag);
extern void DrawVisibleSceneSlots(void);
extern void RunFlaggedEventCallbacks(void);
extern void UpdateActorSlotsAndBillboards(void);
/* FieldScene_DrawHookNoop returns the value it is given. Here its result is unused, and the ROM
   calls it with whatever r0 holds after the previous call: CodeWarrior keeps the bare
   call, other compilers pass 0. */
#if defined(__MWERKS__)
extern void FieldScene_DrawHookNoop(void);
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop()
#else
extern u32 FieldScene_DrawHookNoop(u32 value);
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop(0)
#endif

void DrawOv032FieldScene(void) {
    UpdateActiveSubModeCamera(1);
    DrawVisibleSceneSlots();
    RunFlaggedEventCallbacks();
    UpdateActorSlotsAndBillboards();
    FieldScene_DrawHookNoopNoArg();
}

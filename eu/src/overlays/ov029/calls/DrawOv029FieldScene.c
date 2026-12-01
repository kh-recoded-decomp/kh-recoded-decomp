extern void UpdateActiveSubModeCamera();
extern void DrawVisibleSceneSlots();
extern void RunFlaggedEventCallbacks();
extern void UpdateActorSlotsAndBillboards();
/* FieldScene_DrawHookNoop returns the value it is given. Here its result is unused, and the ROM
   calls it with whatever r0 holds after the previous call: CodeWarrior keeps the bare
   call, other compilers pass 0. */
#if defined(__MWERKS__)
extern void FieldScene_DrawHookNoop();
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop()
#else
extern unsigned int FieldScene_DrawHookNoop(unsigned int value);
#define FieldScene_DrawHookNoopNoArg() FieldScene_DrawHookNoop(0)
#endif

void DrawOv029FieldScene(void)
{
    UpdateActiveSubModeCamera(1);
    DrawVisibleSceneSlots();
    RunFlaggedEventCallbacks();
    UpdateActorSlotsAndBillboards();
    FieldScene_DrawHookNoopNoArg();
}

#include "nitro/types.h"

#define func_ov001_020681c4 GetSceneResourceHandle
#define func_ov001_020681d4 GetSceneEntryResourceId

extern u32 gOv030SceneWork;
extern s32 UpdateMenuItemLoading(void);
extern void TriggerQueuedStageEventPairs(void);
extern void HighlightSelectedMenuPanels(void);
extern void InvokeSceneCallback(void);
extern int GetCurrentSceneEntryIndex(void);
extern u32 GetSlotEntryValue(int index);
extern u32 GetMenuItemValue(int index);
extern void SetCachedSoundParams(u32 a, u32 b, u32 c);
extern void InvokeListNodeCallbacks(void);
extern void QueueAreaSoundArchives(void);
extern u32 func_ov001_020681d4(int index);
extern u32 func_ov001_020681c4(void);
extern void SetPanelHeaderText(const u16 *prefix, const u16 *name);

u32 Ov030SceneState_FinishMenuResourceLoad(void)
{
    s32 ready;
    u32 valueA;
    u32 valueB;

    ready = UpdateMenuItemLoading();
    if (ready == 0) {
        return 0xffffffff;
    }
    TriggerQueuedStageEventPairs();
    HighlightSelectedMenuPanels();
    InvokeSceneCallback();
    valueA = GetSlotEntryValue(GetCurrentSceneEntryIndex());
    valueB = GetMenuItemValue(GetCurrentSceneEntryIndex());
    SetCachedSoundParams(valueA, valueB, 0x7f);
    InvokeListNodeCallbacks();
    QueueAreaSoundArchives();
    valueA = func_ov001_020681d4(GetCurrentSceneEntryIndex());
    valueB = func_ov001_020681c4();
    SetPanelHeaderText((const u16 *)valueB, (const u16 *)valueA);
    *(u16 *)(gOv030SceneWork + 6) = *(u16 *)(gOv030SceneWork + 6) | 0x8000;
    return 5;
}

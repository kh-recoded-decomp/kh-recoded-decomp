#include "nitro/types.h"

extern u32 gMovieContextState;
extern int GetSessionScriptRunMask(void);
extern void PushVramState(void);
extern void LoadAreaSceneDefinition(void);
extern void InitEventGroupTable(void);
extern void CreateMaterialFadeWork(int width, int height, int mode);

u32 AreaSceneState_LoadInitialResources(void) {
    if (GetSessionScriptRunMask() != 0) {
        return 0xffffffff;
    }
    PushVramState();
    LoadAreaSceneDefinition();
    InitEventGroupTable();
    CreateMaterialFadeWork((int)*(s16 *)(gMovieContextState + 0x46),
                        (int)*(s16 *)(gMovieContextState + 0x48),
                        (u8)(*(u8 *)(gMovieContextState + 0x42)));
    *(u16 *)(gMovieContextState + 6) = *(u16 *)(gMovieContextState + 6) | 0x8000;
    return 1;
}

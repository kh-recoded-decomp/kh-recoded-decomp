#include "nitro/types.h"

typedef struct ScriptSceneData {
    u8 pad_00[0x4c];
    void **actorObjects;
} ScriptSceneData;

typedef struct ScriptContext {
    u8 pad_000[0x1c8];
    ScriptSceneData *scene;
} ScriptContext;

extern void PopVramState_020365f0(void);
#if defined(__MWERKS__)
extern void *func_02036810(u16 slotIndex);
#define func_02036810Narrow func_02036810
#else
extern void *func_02036810(int slotIndex);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02036810Narrow(a0) func_02036810((u16)(a0))
#endif
#if defined(__MWERKS__)
extern u16 func_02036588(u16 slotIndex);
#define func_02036588Narrow func_02036588
#else
extern u16 func_02036588(int slotIndex);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02036588Narrow(a0) func_02036588((u16)(a0))
#endif
extern void func_ov001_02089f1c(void *actor);

int ScriptCmd_ReleaseSceneActors_0208d5ac(ScriptContext *context)
{
    int index;

    PopVramState_020365f0();
    if (context->scene->actorObjects != NULL) {
        for (index = 0; index < 0x200; index++) {
            if (func_02036810Narrow(index) == NULL || (func_02036588Narrow(index) & 4) == 0) {
                if (context->scene->actorObjects[index] != NULL) {
                    func_ov001_02089f1c(context->scene->actorObjects[index]);
                }
            }
        }
    }
    return 1;
}

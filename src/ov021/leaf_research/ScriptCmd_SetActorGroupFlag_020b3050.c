#include "nitro/types.h"

extern u32 func_ov001_020969e0();
extern u32 func_ov021_020b0250();
extern u32 func_ov021_020b0374(void *context, void *value);

/* Leaf script command: disables actor group flag. */
u32 ScriptCmd_SetActorGroupFlag_020b3050(u32 context, void *arg1)
{
    s32 actor;

    actor = func_ov021_020b0374(context, arg1);
    actor = func_ov021_020b0250(context, *(u32 *)(actor + 4));
    if (actor != 0) {
        func_ov001_020969e0(actor, 0);
    }
    return 0;
}

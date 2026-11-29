#include "nitro/types.h"

typedef struct ScriptObj {
    u8 pad_00[0x628];
    s32 flag;
} ScriptObj;

extern int ScriptVm_ReadOperandInt_02025de4(void *obj, void *cmd);
extern s32 func_ov001_02063a38(void);
extern void func_ov036_020bd980(s32 a, s32 b);
#if defined(__MWERKS__)
extern int func_020262a4(void);
#else
extern int func_020262a4(s32 soundId);
#endif
extern int SetSelectionIfChanged_0204d73c(int selection);
extern s8 data_02055e00;

int func_020265d8(ScriptObj *obj, void *cmd)
{
    int a = ScriptVm_ReadOperandInt_02025de4(obj, cmd);
#if defined(__MWERKS__)
    if (func_ov001_02063a38() == 8) {
        func_ov036_020bd980(a, 0);
        if (obj->flag != 0) {
            return 1;
        }
    }
    if (func_020262a4() != 0) {
#else
    /* IsSoundParamStale reads a sound ID from r0, and the ROM leaves there the session state, or
       obj->flag (0) after the state-8 branch. CodeWarrior can't name that value at the call. */
    s32 soundId = func_ov001_02063a38();
    if (soundId == 8) {
        func_ov036_020bd980(a, 0);
        soundId = obj->flag;
        if (soundId != 0) {
            return 1;
        }
    }
    if (func_020262a4(soundId) != 0) {
#endif
        data_02055e00 = a;
        SetSelectionIfChanged_0204d73c((u8)a);
    }
    return 1;
}

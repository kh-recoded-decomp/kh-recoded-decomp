#include "nitro/types.h"

extern void func_02035dd0(void);
extern void func_ov001_02067d48(void);
extern void func_ov001_0206daa8(void);
/* func_ov001_020876ac returns the value it is given. Here its result is unused, and the ROM
   calls it with whatever r0 holds after the previous call: CodeWarrior keeps the bare
   call, other compilers pass 0. */
#if defined(__MWERKS__)
extern void func_ov001_020876ac(void);
#define func_ov001_020876acNoArg() func_ov001_020876ac()
#else
extern u32 func_ov001_020876ac(u32 value);
#define func_ov001_020876acNoArg() func_ov001_020876ac(0)
#endif
extern void func_ov021_020af508(s32 value);

void func_ov028_020bae48(void)
{
    func_ov021_020af508(1);
    func_ov001_02067d48();
    func_ov001_0206daa8();
    func_02035dd0();
    func_ov001_020876acNoArg();
}

extern void func_ov021_020af508();
extern void func_ov001_02067d48();
extern void func_ov001_0206daa8();
extern void func_02035dd0();
/* _fp_init_020876ac returns the value it is given. Here its result is unused, and the ROM
   calls it with whatever r0 holds after the previous call: CodeWarrior keeps the bare
   call, other compilers pass 0. */
#if defined(__MWERKS__)
extern void _fp_init_020876ac();
#define _fp_init_020876acNoArg() _fp_init_020876ac()
#else
extern unsigned int _fp_init_020876ac(unsigned int value);
#define _fp_init_020876acNoArg() _fp_init_020876ac(0)
#endif

void func_ov029_020ba84c(void)
{
    func_ov021_020af508(1);
    func_ov001_02067d48();
    func_ov001_0206daa8();
    func_02035dd0();
    _fp_init_020876acNoArg();
}

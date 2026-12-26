extern void func_020737c4(int state);
extern int func_02011738(void *fn, void *arg);
#if defined(__MWERKS__)
extern void func_020737d4(void);
#else
extern void func_020737d4(int code);
#endif
extern void func_02073830(void);
extern int data_0207ea20;

int advance_wireless_task_step_020737f0(void) {
    func_020737c4(3);
#if defined(__MWERKS__)
    if (func_02011738((void *)&func_02073830, &data_0207ea20) == 2) {
        return 1;
    }
    func_020737d4();
#else /* the result is still in r0 on the DS */
    int code = func_02011738((void *)&func_02073830, &data_0207ea20);
    if (code == 2) {
        return 1;
    }
    func_020737d4(code);
#endif
    func_020737c4(9);
    return 0;
}

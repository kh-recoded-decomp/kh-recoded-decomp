/* Target-derived C from the Ghidra body at arm9:func_0200b178. */
extern int func_02004938(void);
#ifndef NITRO_OS_INTERRUPT_STATE_H
extern void func_0200494c(int state);
#endif
extern void func_02002af8(void *queue);
#if defined(__MWERKS__)
extern void func_0200a200(void *file);
#else
extern void func_0200a200(void *file, int result);
#endif
extern int func_0200a67c(void *archive, int arg);
extern void func_0200a828(void *command);

void CompleteFileTransfer_0200b178(void *context, int result)
{
    char *file = *(char **)((char *)context + 8);
    unsigned int *status = (unsigned int *)(file + 0xc);
    int state;
    void *next;

    if ((*status & 4) != 0) {
        state = func_02004938();
        *status |= 8;
        *(int *)(file + 0x14) = result;
        func_02002af8(file + 0x18);
        func_0200494c(state);
        return;
    }

#if defined(__MWERKS__)
    func_0200a200(file);
#else /* the result is still in r1 on the DS */
    func_0200a200(file, result);
#endif
    next = (void *)func_0200a67c(context, 1);
    if (next == 0) {
        return;
    }
    func_0200a828(next);
}

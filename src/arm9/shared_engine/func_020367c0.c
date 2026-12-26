extern int func_0202fdcc();

#if defined(__MWERKS__)
int func_020367c0(int arg0) {
    return func_0202fdcc(arg0 + 0x10);
}
#else
/* The node arrives in r1 and reaches func_0202fdcc untouched
   on the DS; elsewhere it has to be passed on. */
int func_020367c0(int arg0, int arg1) {
    return func_0202fdcc(arg0 + 0x10, arg1);
}
#endif

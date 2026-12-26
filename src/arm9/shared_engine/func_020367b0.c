extern int func_0202fdb8();

#if defined(__MWERKS__)
int func_020367b0(int arg0) {
    return func_0202fdb8(arg0 + 0x10);
}
#else
/* The node arrives in r1 and reaches func_0202fdb8 untouched
   on the DS; elsewhere it has to be passed on. */
int func_020367b0(int arg0, int arg1) {
    return func_0202fdb8(arg0 + 0x10, arg1);
}
#endif

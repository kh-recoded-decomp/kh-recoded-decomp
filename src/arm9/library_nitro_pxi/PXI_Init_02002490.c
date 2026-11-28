typedef unsigned int size_t;
typedef char *va_list;

extern int PXI_InitFifo(char *dst, size_t len, const char *fmt, va_list vlist);

int PXI_Init_02002490(char *dst, size_t len, const char *fmt, va_list vlist)
{
    return PXI_InitFifo(dst, len, fmt, vlist);
}

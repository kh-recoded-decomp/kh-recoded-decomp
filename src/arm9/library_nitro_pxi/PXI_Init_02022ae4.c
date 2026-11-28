extern int PXI_InitFifo(const char *left, const char *right, int maxLength);

int PXI_Init_02022ae4(const char *left, const char *right, int maxLength)
{
    return PXI_InitFifo(left, right, maxLength);
}

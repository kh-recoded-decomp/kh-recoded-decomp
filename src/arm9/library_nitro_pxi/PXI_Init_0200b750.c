typedef struct Context Context;

extern int PXI_InitFifo(Context *self, int unused1, int unused2, int unused3);

int PXI_Init_0200b750(Context *self, int unused1, int unused2, int unused3)
{
    return PXI_InitFifo(self, unused1, unused2, unused3);
}

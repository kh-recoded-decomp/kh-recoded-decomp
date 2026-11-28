typedef struct NNSG3dRS NNSG3dRS;

extern void PXI_InitFifo(NNSG3dRS *rs);

void PXI_Init_0202f5bc(NNSG3dRS *rs)
{
    PXI_InitFifo(rs);
}

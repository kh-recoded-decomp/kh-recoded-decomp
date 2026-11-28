typedef struct VecFx32 VecFx32;

extern VecFx32 *PXI_InitFifo(int index);

VecFx32 *PXI_Init_020a7c88(int index)
{
    return PXI_InitFifo(index);
}

typedef struct Block Block;

extern void PXI_InitFifo(Block *block);

void PXI_Init_020a28f4(Block *block)
{
    PXI_InitFifo(block);
}

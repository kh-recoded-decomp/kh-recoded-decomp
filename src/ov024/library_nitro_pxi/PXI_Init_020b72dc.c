typedef struct Ov024Board Ov024Board;

extern void PXI_InitFifo(Ov024Board *board);

void PXI_Init_020b72dc(Ov024Board *board)
{
    PXI_InitFifo(board);
}

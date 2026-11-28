typedef struct NNSSndSeqPlayer NNSSndSeqPlayer;

extern void PXI_InitFifo(NNSSndSeqPlayer * seqPlayer);

void PXI_Init_0201db74(NNSSndSeqPlayer * seqPlayer)
{
    PXI_InitFifo(seqPlayer);
}

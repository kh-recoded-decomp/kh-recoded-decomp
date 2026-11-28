#include "nitro/types.h"

typedef struct NNSG2dAnimBankData NNSG2dAnimBankData;

extern BOOL PXI_InitFifo(void * pNanrFile, NNSG2dAnimBankData ** ppAnimBank);

BOOL PXI_Init_02014a5c(void * pNanrFile, NNSG2dAnimBankData ** ppAnimBank)
{
    return PXI_InitFifo(pNanrFile, ppAnimBank);
}

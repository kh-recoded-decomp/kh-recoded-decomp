#include "nitro/types.h"

typedef struct ScriptOperand ScriptOperand;

extern BOOL PXI_InitFifo(void *context, ScriptOperand *operands);

BOOL PXI_Init_020be55c(void *context, ScriptOperand *operands)
{
    return PXI_InitFifo(context, operands);
}

#include "nitro/types.h"

typedef struct ScriptOperand {
    s16 type;
    s16 pad_02;
    u32 value;
} ScriptOperand;

typedef struct ScriptContext ScriptContext;

extern int ScriptVm_ReadOperandInt(ScriptContext *context, ScriptOperand *operand);
extern void *GetScriptInventoryEntryCount(void);
extern void WriteSessionPackedBits(int bitOffset, u32 bitCount, u32 value);

BOOL ScriptCmd_StoreFifoReady(ScriptContext *context, ScriptOperand *operands)
{
    u32 field = operands[0].value;
    u16 bitOffset = field;
    u8 bitCount = (u16)(field >> 16);
    BOOL ready;

    ScriptVm_ReadOperandInt(context, &operands[1]);
    if (GetScriptInventoryEntryCount() != NULL) {
        ready = TRUE;
    } else {
        ready = FALSE;
    }
    WriteSessionPackedBits((u16)bitOffset, (u8)bitCount, ready);
    return TRUE;
}

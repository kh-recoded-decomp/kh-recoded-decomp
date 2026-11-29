#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct ScriptOperand {
    s16 type;
    s16 pad_02;
    s32 value;
} ScriptOperand;

extern int ScriptVm_ReadOperandInt(void *vm, ScriptOperand *operand);
extern fx32 ScriptVm_ReadOperandFx32(void *vm, ScriptOperand *operand);
extern void *GetFieldEntryPoolAtIndex(int tableIndex);
extern void SpawnPanelBlock(void *table, int objectId, int slot, int packedLow, int packedHigh, VecFx32 *position, s8 sizeX, s8 sizeY, s8 sizeZ, fx32 param);

int ScriptCmd_SpawnPanelBlock(void *vm, ScriptOperand *operands)
{
    int tableIndex = ScriptVm_ReadOperandInt(vm, operands);
    int objectId = ScriptVm_ReadOperandInt(vm, operands + 1);
    int slot = ScriptVm_ReadOperandInt(vm, operands + 2);
    u32 packed = operands[3].value;
    VecFx32 position;
    fx32 param;
    int sizeX;
    int sizeY;
    int sizeZ;

    position.x = ScriptVm_ReadOperandFx32(vm, operands + 4);
    position.y = ScriptVm_ReadOperandFx32(vm, operands + 5);
    position.z = ScriptVm_ReadOperandFx32(vm, operands + 6);
    param = ScriptVm_ReadOperandFx32(vm, operands + 7);
    sizeX = ScriptVm_ReadOperandInt(vm, operands + 8);
    sizeY = ScriptVm_ReadOperandInt(vm, operands + 9);
    sizeZ = ScriptVm_ReadOperandInt(vm, operands + 10);

    SpawnPanelBlock(GetFieldEntryPoolAtIndex(tableIndex), (u16)objectId, slot, (u16)packed, (u8)((u16)(packed >> 16)), &position,
                        sizeX, sizeY, sizeZ, param);
    return 1;
}

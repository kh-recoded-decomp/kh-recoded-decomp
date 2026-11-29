#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct {
    u32 flags;
    u16 drawFlags;
    u8 pad_006[0x7a];
    s16 tilt;
} StageObject;

typedef struct {
    u8 kind;
    u8 pad_001;
    u8 column;
    u8 row;
    u8 pad_004[4];
    u32 flags;
    u8 pad_00c[0x120];
    fx32 groundHeight;
    u8 pad_130[0x3c];
    StageObject object;
    u8 pad_1f0[0x24];
    VecFx32 position;
    u8 pad_220[0x110];
    void *resource;
    u8 pad_334[0x180];
} StageEntry;

typedef struct {
    u8 pad_00[0x14];
    StageEntry *entries;
} StageWork;

typedef struct {
    u8 pad_00[0x3e];
    u8 kind;
} SpawnParams;

extern u8 *data_ov035_020bc4e0;
extern u8 data_ov041_020cf780[];
extern void func_ov041_020c14c8(int index, SpawnParams *params, int position);
extern void func_ov041_020c18cc(int index, int kind);
extern void func_ov041_020bd46c(int kind, void *resource);
extern void GetStageGridPosition_020c2b5c(VecFx32 *out, int column, int row);
extern void Obj_SetPosition_0203569c(StageObject *object, const VecFx32 *pos);

void SpawnStageEntry_020c09cc(int index, SpawnParams *params, int position) {
    StageEntry *entry = &(*(StageWork **)(data_ov035_020bc4e0 + 0xb8))->entries[index];
    int tilt;
    VecFx32 pos;
    VecFx32 gridPos;

    if (params->kind == 0x63) {
        params->kind = 0xfd;
    }
    func_ov041_020c14c8(index, params, position);
    func_ov041_020c18cc(index, (u8)params->kind);
    if (entry->kind != 0xfd) {
        func_ov041_020bd46c((u8)entry->kind, entry->resource);
    }
    if (entry->flags & 1) {
        if (entry->kind == 0xfd) {
            tilt = 0x3ffc;
        } else {
            tilt = (0x5a - data_ov041_020cf780[entry->kind]) * 0xb6;
        }
    } else {
        tilt = -0x3ffc;
    }
    GetStageGridPosition_020c2b5c(&gridPos, entry->column, entry->row);
    Obj_SetPosition_0203569c(&entry->object, &gridPos);
    if ((entry->object.flags & 0x20) == 0) {
        entry->object.tilt = tilt;
        entry->object.drawFlags |= 0x20;
    }
    pos = entry->position;
    pos.y += entry->groundHeight;
    Obj_SetPosition_0203569c(&entry->object, &pos);
}

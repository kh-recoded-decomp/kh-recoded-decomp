#include "nitro/types.h"

typedef struct MatrixNode {
    u8 pad_00[4];
    s16 recordIndex;
    u16 groupIndex;
} MatrixNode;

typedef struct NodeGroup {
    MatrixNode *nodes[20];
} NodeGroup;

typedef struct MatrixMenu {
    u8 pad_00000[0x12dd4];
    MatrixNode *current;
    u8 pad_12dd8[0x12de4 - 0x12dd8];
    NodeGroup groups[1];
} MatrixMenu;

extern void *GetRecordSlotPair0Entry_02051ec8(s32 index);
extern void func_ov075_020c5bb0(void *target, void *record, int kind);

void DrawNodeGroupRecords_020c5c58(MatrixMenu *menu, void *target, int defaultIndex)
{
    MatrixNode *current = menu->current;
    MatrixNode **node = menu->groups[current->groupIndex].nodes;

    do {
        u8 kind = (current == *node) + 1;
        int index;

        if (kind != 1) {
            index = defaultIndex;
        } else {
            index = (*node)->recordIndex;
        }
        func_ov075_020c5bb0(target, GetRecordSlotPair0Entry_02051ec8(index), (u8)kind);
        node++;
    } while (*node != NULL);
}
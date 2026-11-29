#include "nitro/types.h"

typedef struct RowEntry {
    u16 value;
    u16 y;
    u16 width;
    u16 depth;
} RowEntry;

typedef struct RowTable {
    u8 pad_00[6];
    u16 count;
    RowEntry entries[1];
} RowTable;

typedef struct ListNode {
    u8 pad_00[4];
    u16 id;
    u16 parentRow;
    u16 childRow;
    u16 depth;
} ListNode;

typedef struct NodeTable {
    u8 pad_00[6];
    volatile u16 count;
    ListNode *nodes[1];
} NodeTable;

typedef struct ListData {
    u8 pad_00[2];
    u16 baseTile;
    RowTable *rows;
    NodeTable *nodes;
} ListData;

typedef struct ListPanel {
    void (*onChange)(void);
    ListData *list;
    u8 pad_08[4];
    int screen;
    u8 pad_10[0x60];
    ListNode *path[3];
    u8 level;
    u8 pad_7d[3];
    u8 *rowStates;
    u8 *nodeStates;
    u8 pad_88[0x18];
    int locked;
    int selectedIndex;
} ListPanel;

extern void func_ov073_020c2e48(ListPanel *panel, int depth, ListNode **saved);
extern void func_ov073_020c2f90(ListPanel *panel, int value, int screen, int y, int width, u16 tile, int palette);
extern void RefreshListRowColors_020c2dc4(ListPanel *panel);

BOOL ExpandListRow_020c32a8(ListPanel *panel, int row)
{
    int parentRow;
    int baseTile = panel->list->baseTile;
    NodeTable *nodes = panel->list->nodes;
    RowTable *rows = panel->list->rows;
    BOOL found = FALSE;
    ListNode *saved[3] = {NULL, NULL, NULL};
    int selDepth = (rows->entries[panel->selectedIndex].y - 2) / 16;
    int depth = (rows->entries[row].y - 2) / 16;
    int i;
    int level;
    int tile;
    int palette;
    RowEntry *entry;
    ListNode *node;

    if (depth <= selDepth || depth == 0) {
        return FALSE;
    }
    if (panel->path[depth - 1] != NULL) {
        parentRow = panel->path[depth - 1]->parentRow;
        for (i = 0; i < nodes->count; i++) {
            node = nodes->nodes[i];
            if (parentRow == node->parentRow && row == node->childRow) {
                found = TRUE;
                break;
            }
        }
        if (!found) {
            return FALSE;
        }
        for (i = 0; i < rows->count; i++) {
            entry = &rows->entries[i];
            if ((entry->y - 2) / 16 > selDepth) {
                if (panel->rowStates[i] == 3) {
                    func_ov073_020c2f90(panel, (u16)entry->value, panel->screen, (u16)entry->y, (u16)entry->width, 1, (u16)0xb);
                } else {
                    func_ov073_020c2f90(panel, (u16)entry->value, panel->screen, (u16)entry->y, (u16)entry->width, baseTile + i * 0x18, (u16)0xc);
                }
            }
        }
        for (i = depth - 1; i < 3; i++) {
            if ((saved[i] = panel->path[i]) != NULL) {
                int child = saved[i]->childRow;
                entry = &rows->entries[child];
                func_ov073_020c2f90(panel, (u16)entry->value, panel->screen, (u16)entry->y, (u16)entry->width, baseTile + child * 0x18, (u16)0xc);
            }
        }
        for (i = 0; i < nodes->count; i++) {
            node = nodes->nodes[i];
            if (parentRow == node->parentRow && row == node->childRow) {
                panel->path[depth - 1] = node;
                break;
            }
        }
        func_ov073_020c2e48(panel, depth, saved);
        for (level = 0; level < 3; level++) {
            int child;
            if (panel->path[level] == NULL) {
                for (i = 0; i < rows->count; i++) {
                    entry = &rows->entries[i];
                    if ((entry->y - 2) / 16 > level) {
                        if (panel->rowStates[i] == 3) {
                            tile = 1;
                        } else {
                            tile = baseTile + i * 0x18;
                        }
                        func_ov073_020c2f90(panel, (u16)entry->value, panel->screen, (u16)entry->y, (u16)entry->width, tile, (u16)0xb);
                    }
                }
                break;
            }
            child = panel->path[level]->childRow;
            entry = &rows->entries[child];
            palette = 9;
            if ((entry->y - 2) / 16 <= (rows->entries[panel->selectedIndex].y - 2) / 16 && panel->locked == 0) {
                palette = 10;
            }
            func_ov073_020c2f90(panel, (u16)entry->value, panel->screen, (u16)entry->y, (u16)entry->width, baseTile + child * 0x18, (u16)palette);
        }
        if (panel->onChange != NULL) {
            panel->onChange();
        }
        RefreshListRowColors_020c2dc4(panel);
        return TRUE;
    }
    return found;
}

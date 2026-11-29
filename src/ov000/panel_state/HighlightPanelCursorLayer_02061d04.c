#include "nitro/types.h"

typedef struct LayerRange {
    int offset;
    int size;
} LayerRange;

typedef struct Panel {
    u8 pad_00[0x50];
    s32 cursorIndex;
    u8 pad_54[0x224 - 0x54];
    u8 layerManager[0x6434];
    BOOL layersReady;
    int layerIds[4];
    int overlayLayerId;
    int backLayerId;
} Panel;

extern const LayerRange data_ov000_0206379c;

extern void func_0204f13c(void *manager, int layerId, LayerRange *range);
extern void func_0204f378(void *manager, int layerId, int flag);
extern void func_0204f204(void *manager, int layerId, int visible);

void HighlightPanelCursorLayer_02061d04(Panel *panel)
{
    LayerRange range = data_ov000_0206379c;
    int i;

    range.size = panel->cursorIndex * 0x14000 + 0x68000;
    func_0204f13c(panel->layerManager, panel->backLayerId, &range);
    func_0204f378(panel->layerManager, panel->backLayerId, 1);

    for (i = 0; i < 4; i++) {
        func_0204f204(panel->layerManager, panel->layerIds[i], (u16)(i == panel->cursorIndex));
    }
}

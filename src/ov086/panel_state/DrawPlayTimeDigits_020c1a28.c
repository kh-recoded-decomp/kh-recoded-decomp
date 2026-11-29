#include "nitro/types.h"

typedef struct {
    u8 pad0[0x110];
    int digitCells[9];
} RecordPanel;

extern void *func_ov039_020bc1cc(void);
extern void func_0204f204(void *widget, int cell, int frame);
extern void func_0204f378(void *widget, int cell, BOOL visible);

void DrawPlayTimeDigits_020c1a28(RecordPanel *panel, u32 seconds)
{
    void *widget = func_ov039_020bc1cc();
    int i;

    if (seconds >= 3600000) {
        seconds = 3600000 - 1;
    }
    func_0204f204(widget, panel->digitCells[0], (u16)(seconds % 10));
    seconds /= 10;
    func_0204f204(widget, panel->digitCells[1], (u16)(seconds % 6));
    seconds /= 6;
    func_0204f204(widget, panel->digitCells[3], (u16)(seconds % 10));
    seconds /= 10;
    func_0204f204(widget, panel->digitCells[4], (u16)(seconds % 6));
    seconds /= 6;
    i = 6;
    do {
        func_0204f378(widget, panel->digitCells[i], TRUE);
        func_0204f204(widget, panel->digitCells[i], (u16)(seconds % 10));
        seconds /= 10;
        i++;
    } while (seconds != 0);
    for (; i < 9; i++) {
        func_0204f378(widget, panel->digitCells[i], FALSE);
    }
}

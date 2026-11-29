#include "nitro/types.h"

typedef struct FieldEntry {
    u8 pad_00[0x10];
    s32 kind;
    u8 pad_14[0x8];
    void *labels[2];
    s32 labelIndex;
    u16 flags;
    u16 count;
} FieldEntry;

extern void *GetSceneTagTracker(void);
extern void SelectListNodeOrFirst(void *text, void *node);
extern void SetFieldAt2C(void *text, u16 value);
extern void WriteTileBlockToScreen(void *text, u16 *screen, int x, int y, int palette);
#if defined(__MWERKS__)
extern void *FindActiveRecordById(void *pool, u16 recordId);
#define FindActiveRecordByIdNarrow FindActiveRecordById
#else
extern void *FindActiveRecordById(void *pool, u32 recordId);
/* The conversions the CodeWarrior prototype makes at each call. */
#define FindActiveRecordByIdNarrow(a0, a1) FindActiveRecordById(a0, (u16)(a1))
#endif
#if defined(__MWERKS__)
extern void StampTileRegionPalette(void *pool, void *record, u8 palette);
#define StampTileRegionPaletteNarrow StampTileRegionPalette
#else
extern void StampTileRegionPalette(void *pool, void *record, int palette);
/* The conversions the CodeWarrior prototype makes at each call. */
#define StampTileRegionPaletteNarrow(a0, a1, a2) StampTileRegionPalette(a0, a1, (u8)(a2))
#endif
extern void InvokeTrackerRecordAtPosition(void *tracker, void *record, s16 x, s16 y);
extern void Text_UploadTileBuffer(void *text);

void DrawFieldEntryRow(void *text, FieldEntry *entry, u16 *screen, int slot, int x, int y, int color)
{
    void *tracker = GetSceneTagTracker();
    u16 palette = color;
    int digit;
    s16 count;
    int tens;
    int ones;

    SelectListNodeOrFirst(text, entry->labels[entry->labelIndex]);
    SetFieldAt2C(text, (slot + 1) * 0x10 + 0x330);
    if (!(entry->flags & 1) || !(entry->flags & 4)) {
        palette = 10;
    }
    WriteTileBlockToScreen(text, screen, x, y, palette);
    switch (entry->kind) {
    case 3:
        count = entry->count > 9 ? 9 : entry->count;
        digit = count + 0x28;
        StampTileRegionPaletteNarrow(tracker, FindActiveRecordByIdNarrow(tracker, digit), palette);
        InvokeTrackerRecordAtPosition(tracker, FindActiveRecordByIdNarrow(tracker, digit), x + 7, y + 1);
        break;
    case 5:
        count = entry->count > 99 ? 99 : entry->count;
        if (count >= 10) {
            tens = count / 10 + 0x28;
            StampTileRegionPaletteNarrow(tracker, FindActiveRecordByIdNarrow(tracker, tens), palette);
            InvokeTrackerRecordAtPosition(tracker, FindActiveRecordByIdNarrow(tracker, tens), x + 7, y + 1);
            ones = count % 10;
            StampTileRegionPaletteNarrow(tracker, FindActiveRecordByIdNarrow(tracker, ones + 0x28), palette);
            InvokeTrackerRecordAtPosition(tracker, FindActiveRecordByIdNarrow(tracker, ones + 0x46), x + 8, y + 1);
        } else {
            digit = count + 0x28;
            StampTileRegionPaletteNarrow(tracker, FindActiveRecordByIdNarrow(tracker, digit), palette);
            InvokeTrackerRecordAtPosition(tracker, FindActiveRecordByIdNarrow(tracker, digit), x + 7, y + 1);
        }
        break;
    }
    Text_UploadTileBuffer(text);
    entry->flags &= ~2;
}

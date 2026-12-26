#include "nitro/types.h"

typedef struct {
    u8 pad_00[4];
    u32 low : 16;
    u32 state : 8;
#if !defined(__MWERKS__)
    u32 : 0; /* CodeWarrior gives the bit-fields above their whole u32 */
#endif
    u8 pad_08[8];
    u16 counter;
    u8 pad_12[0x1ce];
} RowEntry;

typedef struct {
    u8 pad_00[0xcc];
    RowEntry *rows;
} RowOwner;

extern s32 func_ov032_020bbc18(void *owner, s32 index);

void AdvanceRowCounter_020bd440(RowOwner *owner, int index)
{
    RowEntry *row = &owner->rows[index];
    if (row->state <= 3) {
        if (row->counter < func_ov032_020bbc18(owner, index)) {
            row->counter++;
        }
    } else {
        row->counter = 0;
    }
}

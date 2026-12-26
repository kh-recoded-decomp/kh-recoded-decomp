#include "nitro/types.h"

typedef struct {
    int header;
    u32 current : 4;
    u32 target : 4;
#if !defined(__MWERKS__)
    u32 : 0; /* CodeWarrior gives the bit-fields above their whole u32 */
#endif
    u8 pad_08[0x1d8];
} RowEntry;

typedef struct {
    u8 pad_00[0xcc];
    RowEntry *rows;
} RowOwner;

extern BOOL HasPendingNibbleChange_020bbf30(RowEntry *row);
extern int func_ov032_020bbf20(RowOwner *owner, int index);

BOOL BeginRowNibbleChange_020bbf48(RowOwner *owner, int index)
{
    RowEntry *row = &owner->rows[index];
    if (HasPendingNibbleChange_020bbf30(row) == FALSE) {
        row->target = func_ov032_020bbf20(owner, index);
        return TRUE;
    }
    return FALSE;
}

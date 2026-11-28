#include "nitro/types.h"

typedef struct ListNode {
    u8 pad_00[4];
    struct ListNode *next;
} ListNode;

typedef struct {
    u8 pad_00[0x60];
    ListNode *listHead;
} OverlayObject;

extern void func_ov017_020a4f20(ListNode **head, int entry);
extern void func_ov017_020a4100(OverlayObject *obj);

void ProcessListHeadIfEmpty_020a3fec(OverlayObject *obj, int arg1)
{
    func_ov017_020a4f20(&obj->listHead, arg1);
    if (obj->listHead->next == obj->listHead) {
        func_ov017_020a4100(obj);
    }
}

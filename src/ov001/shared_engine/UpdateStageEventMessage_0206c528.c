#include "nitro/types.h"

typedef struct EventInfo {
    u16 messageId;
    u16 isMessage : 1;
    u16 isTicker : 1;
    u16 reserved : 14;
    u8 pad_04[0x18];
    u32 tickerMode;
    u32 tickerValue;
} EventInfo;

typedef struct PendingRequest {
    s32 unk_00;
    s32 handle;
    s32 active;
} PendingRequest;

typedef struct Manager {
    u8 pad_00[0x3c];
    PendingRequest request;
} Manager;

extern Manager *g_manager_020a0484;

#if defined(__MWERKS__)
extern int IsStageEventReady_02087c78(u16 id);
#define IsStageEventReady_02087c78Narrow IsStageEventReady_02087c78
#else
extern int IsStageEventReady_02087c78(u32 id);
/* The conversions the CodeWarrior prototype makes at each call. */
#define IsStageEventReady_02087c78Narrow(a0) IsStageEventReady_02087c78((u16)(a0))
#endif
extern u32 GetBoundedEntryField_0206db5c(int index);
#if defined(__MWERKS__)
extern BOOL func_ov001_02087960(u16 id, EventInfo *info);
#define func_ov001_02087960Narrow func_ov001_02087960
#else
extern BOOL func_ov001_02087960(u32 id, EventInfo *info);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_ov001_02087960Narrow(a0, a1) func_ov001_02087960((u16)(a0), a1)
#endif
extern s32 func_ov001_02063a38(void);
extern BOOL IsPlayerEntryFlagSet_02050014(int player, u32 id);
extern void ShowFieldMessageLine_0207163c(u16 tickerMode, u32 tickerValue, int messageId, BOOL resetTicker);
extern void HideFieldMessageLine_0207166c(void);
extern void ResetPendingRequest_0206c614(void);
#if defined(__MWERKS__)
extern void StageRecord_SetFlagBit2_02087d24(u16 id);
#define StageRecord_SetFlagBit2_02087d24Narrow StageRecord_SetFlagBit2_02087d24
#else
extern void StageRecord_SetFlagBit2_02087d24(u32 id);
/* The conversions the CodeWarrior prototype makes at each call. */
#define StageRecord_SetFlagBit2_02087d24Narrow(a0) StageRecord_SetFlagBit2_02087d24((u16)(a0))
#endif
#if defined(__MWERKS__)
extern void *func_ov001_02071690(u16 id);
#define func_ov001_02071690Narrow func_ov001_02071690
#else
extern void *func_ov001_02071690(int id);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_ov001_02071690Narrow(a0) func_ov001_02071690((u16)(a0))
#endif

void UpdateStageEventMessage_0206c528(int id)
{
    PendingRequest *request = &g_manager_020a0484->request;
    EventInfo info;
    BOOL reset;

    switch (request->active) {
    case 0:
        if (id != -1 && IsStageEventReady_02087c78Narrow(id)) {
            reset = FALSE;
            GetBoundedEntryField_0206db5c(0);
            if (func_ov001_02087960Narrow(id, &info)) {
                if ((!info.isTicker || info.isMessage) && func_ov001_02063a38() != 6) {
                    if (IsPlayerEntryFlagSet_02050014(0, 9)) {
                        reset = TRUE;
                    }
                    ShowFieldMessageLine_0207163c(info.tickerMode, (u16)info.tickerValue, info.messageId, reset);
                } else {
                    HideFieldMessageLine_0207166c();
                }
                request->handle = id;
                request->active = 1;
            }
        }
        break;
    case 1:
        if (id == -1) {
            id = request->handle;
        }
        if (!IsStageEventReady_02087c78Narrow(id)) {
            ResetPendingRequest_0206c614();
            return;
        }
        StageRecord_SetFlagBit2_02087d24Narrow(id);
        if (id != request->handle) {
            request->active = 0;
            UpdateStageEventMessage_0206c528(id);
            return;
        }
        if (func_ov001_02087960Narrow(id, &info)) {
            func_ov001_02071690Narrow(info.tickerMode);
        }
        break;
    }
}

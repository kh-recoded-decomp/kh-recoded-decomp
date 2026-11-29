#include "nitro/types.h"

typedef struct BgGraphicsData {
    void *screen;
    void *character;
    void *palette;
} BgGraphicsData;

extern int data_ov039_020bea00;
extern unsigned int BuildSlotImageParams_020bc220(int slot, unsigned int low);
extern u32 func_0202c478(u32 fileId, u32 param2);
extern void GetBgDataFromArchive_0202b554(BgGraphicsData *out, void *archive, int screenIndex, int characterIndex, int paletteIndex);
extern void func_02007250(const void *src, u32 offset, u32 size);
extern void GX_LoadBG3Char_02007b70(const void *src, u32 offset, u32 size);
extern void *FindActiveRecordById_020b8184(void *pool, u32 id);
extern void TagTracker_InvokeCallback_020b8210(void *tracker, int record);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);

void LoadMainBgAndTriggerTags_020bc318(int slot, unsigned int low, int firstTag, int secondTag, s16 thirdTag, u16 paletteIndex)
{
    void *archive = (void *)func_0202c478(BuildSlotImageParams_020bc220(slot, low), 0xe);
    char *tracker = (char *)data_ov039_020bea00 + 0xf8 + 0xc800;
    BgGraphicsData bg;

    GetBgDataFromArchive_0202b554(&bg, archive, -1, 0, paletteIndex);
    func_02007250(*(void **)((char *)bg.palette + 0xc), 0, *(u32 *)((char *)bg.palette + 8));
    GX_LoadBG3Char_02007b70(*(void **)((char *)bg.character + 0x14), 0, *(u32 *)((char *)bg.character + 0x10));
    if (firstTag >= 0) {
        TagTracker_InvokeCallback_020b8210(tracker, (int)FindActiveRecordById_020b8184(tracker, (u16)firstTag));
    }
    if (secondTag >= 0) {
        TagTracker_InvokeCallback_020b8210(tracker, (int)FindActiveRecordById_020b8184(tracker, (u16)secondTag));
    }
    if (thirdTag >= 0) {
        TagTracker_InvokeCallback_020b8210(tracker, (int)FindActiveRecordById_020b8184(tracker, (u16)thirdTag));
    }
    NNSi_FndFreeFromDefaultHeap_0202a1c4(archive);
}

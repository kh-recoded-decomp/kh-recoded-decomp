#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct SaveSnapshot {
    u8 core[0xc49];
    s8 unk_C49;
    u8 rest[0x1cb4 - 0xc4a];
} SaveSnapshot;

typedef struct Checkpoint {
    VecFx32 positions[3];
    u16 angles[3];
    s16 area;
    s16 sessionValue;
    u8 pad_2e[2];
    u32 playTime;
    u8 pad_34[4];
    SaveSnapshot snapshot;
    SaveSnapshot *saved;
} Checkpoint;

typedef struct Session {
    u8 pad_0000[0x20a];
    s16 area;
    u8 pad_020c[0x214 - 0x20c];
    u32 unk_214_0 : 3;
    u32 locked : 1;
#if !defined(__MWERKS__)
    u32 : 0; /* CodeWarrior gives the bit-fields above their whole u32 */
#endif
    u8 pad_0218[0x220 - 0x218];
    Checkpoint checkpoint;
    u8 pad_1f10[0x2748 - 0x1f10];
    VecFx32 positions[3];
    u16 angles[3];
    u8 pad_2772[0x2938 - 0x2772];
    u32 playTime;
} Session;

typedef struct SaveSection {
    u8 pad_00[0x4d];
    s8 unk_4D;
} SaveSection;

typedef struct SaveBits {
    u8 pad_0000[0x2888];
    SaveSection section;
} SaveBits;

extern Session *data_ov001_020a0460;
extern SaveBits *g_saveBits_0205fe0c;

extern int func_ov001_020644b0(void);
extern s32 func_ov001_02063a38(void);
extern BOOL func_ov001_020645c8(u32 value);
extern void StoreSessionDifficultyPreset_0206452c(void);
extern void NNSi_FndFreeFromDefaultHeap_0202a1c4(void *block);
extern void *NNSi_FndAllocFromDefaultHeapEx_0202a19c(u32 size, int align);
extern void func_01ff89a8(const void *src, void *dst, u32 size);
extern void CaptureSaveSnapshot_02062eb4(SaveSnapshot *snapshot);
extern int Session_Exists_02068378(void);
extern int func_ov001_02067ed4(void);

void SaveSessionCheckpoint_02064364(u32 flags)
{
    Session *session = data_ov001_020a0460;
    Checkpoint *checkpoint = &session->checkpoint;
    u32 forced = flags & 0x80;
    int i;

    if (forced && session->locked) {
        return;
    }
    if (!forced) {
        if (func_ov001_020644b0() == 400) {
            return;
        }
        if (func_ov001_02063a38() == 10) {
            return;
        }
        if (func_ov001_020645c8(0x3626)) {
            return;
        }
    }
    if (flags & 2) {
        StoreSessionDifficultyPreset_0206452c();
        if (flags & 0x40) {
            if (checkpoint->saved != NULL) {
                NNSi_FndFreeFromDefaultHeap_0202a1c4(checkpoint->saved);
            }
            checkpoint->saved = NNSi_FndAllocFromDefaultHeapEx_0202a19c(sizeof(SaveSnapshot), -4);
            CaptureSaveSnapshot_02062eb4(checkpoint->saved);
        } else if (!forced && checkpoint->saved != NULL) {
            func_01ff89a8(checkpoint->saved, &checkpoint->snapshot, sizeof(SaveSnapshot));
            NNSi_FndFreeFromDefaultHeap_0202a1c4(checkpoint->saved);
            checkpoint->saved = NULL;
        } else {
            CaptureSaveSnapshot_02062eb4(&checkpoint->snapshot);
        }
        checkpoint->playTime = session->playTime;
    }
    if (flags & 1) {
        for (i = 0; i < 3; i++) {
            checkpoint->positions[i] = session->positions[i];
            checkpoint->angles[i] = session->angles[i];
        }
        checkpoint->area = session->area;
        if (Session_Exists_02068378()) {
            checkpoint->sessionValue = func_ov001_02067ed4();
            checkpoint->snapshot.unk_C49 = g_saveBits_0205fe0c->section.unk_4D;
        } else {
            checkpoint->sessionValue = -1;
        }
    }
}

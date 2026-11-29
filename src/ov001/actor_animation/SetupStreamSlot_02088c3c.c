#include "nitro/types.h"

typedef struct {
    s32 frame;
    s16 id;
    s32 param;
    char name[1];
} StreamSlot;

typedef struct {
    u8 pad_000[0xd18];
    u8 **animHolder;
    u8 pad_d1c[4];
    void *message;
    u8 pad_d24[0xef4 - 0xd24];
    u32 flags;
    u8 pad_ef8[8];
    u32 actorId;
} StreamOwner;

extern char data_ov001_0209f2f0[];
extern char *strcpy_02021e60(char *dst, const char *src);
extern int Strlen_02021e44(const char *str);
extern int strcmp_02021fa8(const char *str1, const char *str2);
extern void *Msg_OpenContainerAndReadHeader_0202cc6c(const char *name, u32 mode, BOOL allocFromEnd);
#if defined(__MWERKS__)
extern int func_0202f4b8(void *anim, u16 index);
#define func_0202f4b8Narrow func_0202f4b8
#else
extern int func_0202f4b8(void *anim, int index);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_0202f4b8Narrow(a0, a1) func_0202f4b8(a0, (u16)(a1))
#endif
#if defined(__MWERKS__)
extern int Anim_GetFrame_0202f4a0(void *anim, u16 index);
#define Anim_GetFrame_0202f4a0Narrow Anim_GetFrame_0202f4a0
#else
extern int Anim_GetFrame_0202f4a0(void *anim, int index);
/* The conversions the CodeWarrior prototype makes at each call. */
#define Anim_GetFrame_0202f4a0Narrow(a0, a1) Anim_GetFrame_0202f4a0(a0, (u16)(a1))
#endif
#if defined(__MWERKS__)
extern int func_020367f0(u16 id);
#define func_020367f0Narrow func_020367f0
#else
extern s16 func_020367f0(int id);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_020367f0Narrow(a0) func_020367f0((u16)(a0))
#endif

BOOL SetupStreamSlot_02088c3c(StreamOwner *owner, StreamSlot *slot, const char *name, s16 id, int animIndex, s32 param, BOOL clampHalf)
{
    if (slot->id == -1) {
        slot->id = id;
        if (name == 0 || name[0] == 0) {
            slot->name[0] = 0;
        } else {
            strcpy_02021e60(slot->name, name);
            if (strcmp_02021fa8(slot->name + (Strlen_02021e44(slot->name) - 3), data_ov001_0209f2f0) == 0
                && owner->message == 0) {
                owner->message = Msg_OpenContainerAndReadHeader_0202cc6c(name, 0xd, FALSE);
            }
        }
        slot->param = param;
        if (animIndex == 0) {
            int length = func_0202f4b8Narrow(*owner->animHolder + 4, animIndex);
            int frame = Anim_GetFrame_0202f4a0Narrow(*owner->animHolder + 4, animIndex);
            if (clampHalf) {
                if (frame < length / 2) {
                    slot->frame = length / 2;
                } else {
                    slot->frame = length;
                }
            } else {
                slot->frame = length;
                if (!(owner->flags & 0x40)) {
                    slot->frame -= func_020367f0Narrow(owner->actorId);
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

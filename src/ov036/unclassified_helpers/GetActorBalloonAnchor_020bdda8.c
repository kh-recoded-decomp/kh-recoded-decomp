#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct SlotPosition {
    fx32 x;
    fx32 y;
} SlotPosition;

typedef struct ScreenPoint {
    s32 x;
    s32 y;
} ScreenPoint;

/* These functions write their result through a pointer (`void f(T *out, ...)`). CodeWarrior calls them in
   the structure-result form, whose temporaries give the ROM's stack layout; other compilers call the
   out-pointer form through the static inline `...Value` helpers. */
#if defined(__MWERKS__)
extern SlotPosition GetActorSlotPosition_020bd0dc(int actorId);
#define GetActorSlotPosition_020bd0dcValue GetActorSlotPosition_020bd0dc
#else
extern void GetActorSlotPosition_020bd0dc(SlotPosition *out, int actorId);
static inline SlotPosition GetActorSlotPosition_020bd0dcValue(int actorId)
{
    SlotPosition out;

    GetActorSlotPosition_020bd0dc(&out, actorId);
    return out;
}
#endif

void GetActorBalloonAnchor_020bdda8(ScreenPoint *outPoint, int actorId)
{
    SlotPosition position = GetActorSlotPosition_020bd0dcValue(actorId);
    ScreenPoint point;

    point.x = (position.x >> 12) < 0x80 ? 0x6c : 0x94;
    if ((position.y >> 12) <= 0x80) {
        point.y = 0x19;
    } else {
        point.y = 0xa7;
    }
    *outPoint = point;
}

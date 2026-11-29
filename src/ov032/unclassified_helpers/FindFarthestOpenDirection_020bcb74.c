#include "nitro/types.h"
#include "nitro/fx_types.h"

extern void func_ov032_020bbc80(void *object, int radius, int direction, VecFx32 *offset);
extern void *func_ov032_020bcaa4(const VecFx32 *origin, int layer, fx32 height, const VecFx32 *offset, VecFx32 *hit);
extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);

int FindFarthestOpenDirection_020bcb74(void *object, int radius, const VecFx32 *origin, fx32 height, int startDirection, u32 blockedMask) {
    VecFx32 hit;
    VecFx32 offset;
    int direction = startDirection;
    int bestDirection = -1;
    fx32 bestDistance = -1;
    int step;

    for (step = 0; step < 16; step++) {
        if (!((1 << direction) & blockedMask)) {
            fx32 distance;
            func_ov032_020bbc80(object, radius, direction, &offset);
            func_ov032_020bcaa4(origin, (u8)7, height, &offset, &hit);
            distance = VEC_DotProduct_01ff9e6c(&hit, &hit);
            if (distance > bestDistance && distance > 0) {
                bestDirection = direction;
                bestDistance = distance;
            }
        }
        direction = (direction + 1) % 16;
    }
    return bestDirection;
}

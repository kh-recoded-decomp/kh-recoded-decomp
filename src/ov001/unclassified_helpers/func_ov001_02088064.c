#include "nitro/types.h"

extern s32 func_ov001_02091aa8(s32 index);
extern s32 func_ov001_02097974(s32 groupId);

s32 func_ov001_02088064(s32 index)
{
    s32 result;

    result = func_ov001_02091aa8(index);
    if (result == 0) {
        return 0;
    }
    result = func_ov001_02097974(result);
    if (result == 0) {
        result = 0;
    }
    return result;
}

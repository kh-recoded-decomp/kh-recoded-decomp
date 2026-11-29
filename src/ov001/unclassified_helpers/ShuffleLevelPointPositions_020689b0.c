#include "nitro/types.h"
#include "nitro/fx_types.h"

typedef struct LevelPoint {
    u8 pad_00[8];
    VecFx32 position;
    u8 pad_14[0x1c];
} LevelPoint;

typedef struct LevelTableFile {
    u8 pad_00[8];
    LevelPoint *points;
} LevelTableFile;

typedef struct LevelTableHolder {
    LevelTableFile *file;
} LevelTableHolder;

extern LevelTableHolder *data_ov001_020a0470;
#if defined(__MWERKS__)
extern u32 func_0202a9d0(u16 range);
#define func_0202a9d0Narrow func_0202a9d0
#else
extern u32 func_0202a9d0(unsigned int range);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_0202a9d0Narrow(a0) func_0202a9d0((u16)(a0))
#endif

void ShuffleLevelPointPositions_020689b0(int count, const int *indices)
{
    LevelTableHolder *holder = data_ov001_020a0470;
    VecFx32 positions[128];
    int order[128];
    int pass;
    int i;
    int j;
    int swap;

    for (i = 0; i < count; i++) {
        positions[i] = holder->file->points[indices[i]].position;
        order[i] = i;
    }
    for (pass = 0; pass < 4; pass++) {
        for (i = 0; i < count; i++) {
            j = func_0202a9d0Narrow(count);
            if (j != i) {
                swap = order[i];
                order[i] = order[j];
                order[j] = swap;
            }
        }
    }
    for (i = 0; i < count; i++) {
        holder->file->points[indices[i]].position = positions[order[i]];
    }
}

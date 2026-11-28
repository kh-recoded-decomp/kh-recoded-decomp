#include "nitro/types.h"

extern void DestroyTaskObjectWrapper(s32 task);
extern void FS_EndOverlay(void *info);
extern void FS_UnloadOverlayImage(void *info);

void UnloadSubsceneOverlayAndDestroyTask(s32 *panel)
{
    if (*panel != 0) {
        DestroyTaskObjectWrapper(*panel);
        *panel = 0;
        FS_EndOverlay(panel + 0x29);
        FS_UnloadOverlayImage(panel + 0x29);
    }
}

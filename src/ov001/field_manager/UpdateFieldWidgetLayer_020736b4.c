#include "nitro/types.h"

typedef struct FieldManagerHandle {
    u32 unk_00;
    void *manager;
} FieldManagerHandle;

extern FieldManagerHandle data_ov001_020a04a4;

extern void *func_ov001_0206ea08(int layer);
extern void *UpdateWidgetLayerDefault_020b9df0(void *widget, int layer);

/* The layer's screen: the bound one, else the one the default update gives. */
void *UpdateFieldWidgetLayer_020736b4(int layer)
{
    void *screen = func_ov001_0206ea08(layer);

    if (screen == 0) {
        screen = UpdateWidgetLayerDefault_020b9df0(data_ov001_020a04a4.manager, layer);
    }
    return screen;
}

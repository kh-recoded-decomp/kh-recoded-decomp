#include "nitro/types.h"

extern int FieldObject_UpdateFall(void *object);
extern int GetSessionFlagsMask20(void);
extern int IsNearFirstEntity(int arg);
extern int ConfigureChannelSlot(int a, int b, int c);

int SwitchObject_UpdateFallAndProximityChannel(int arg) {
    int result;

    FieldObject_UpdateFall(arg);
    result = GetSessionFlagsMask20();
    if ((result == 0) && (result = IsNearFirstEntity(arg), result != 0)) {
        ConfigureChannelSlot(0, 1, 0);
    }
    return 0;
}

#include "src/overlays/ov039/RuntimeState.h"

int RuntimeState_SetObjectId(int objectId) {
    RUNTIME_STATE_TAIL->objectId = objectId;
    return objectId;
}

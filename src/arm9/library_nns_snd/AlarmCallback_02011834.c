#include "nitro/types.h"
#include "nitro/os_types.h"
#include "nitro/pxi.h"
#include "nnsys/snd.h"

extern int StrmCallback(NNSSndStrm * stream, NNSSndStrmCallbackStatus status);
extern int StrmCallback (NNSSndStrm * stream, NNSSndStrmCallbackStatus status);

int AlarmCallback_02011834 (void * arg)
{
    return StrmCallback((NNSSndStrm *)arg, NNS_SND_STRM_CALLBACK_INTERVAL);
}

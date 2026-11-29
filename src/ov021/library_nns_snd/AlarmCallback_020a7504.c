#include "nitro/types.h"
#include "nitro/os_types.h"
#include "nitro/pxi.h"
#include "nnsys/snd.h"

extern BOOL StrmCallback(NNSSndStrm * stream, NNSSndStrmCallbackStatus status);
extern BOOL StrmCallback (NNSSndStrm * stream, NNSSndStrmCallbackStatus status);

BOOL AlarmCallback_020a7504 (void * arg)
{
    return StrmCallback((NNSSndStrm *)arg, NNS_SND_STRM_CALLBACK_INTERVAL);
}

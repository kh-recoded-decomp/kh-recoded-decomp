#include "nitro/os_types.h"

extern OSIntrMode OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(OSIntrMode state);
extern void OSi_RescheduleThread(void *container);

void OS_RescheduleThread_020c4708(void)
{
    OSIntrMode nLast = OS_DisableInterrupts();

    OSi_RescheduleThread(nLast);
    OS_RestoreInterrupts(nLast);
}

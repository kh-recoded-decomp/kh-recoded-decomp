#include "nitro/types.h"

typedef struct {
    int state;
    u32 flags;
    int frameCount;
} StateMachine;

StateMachine *StateMachine_SetState_020c3bc4(StateMachine *machine, int state)
{
    machine->state = state;
    machine->frameCount = 0;
    return machine;
}

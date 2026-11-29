typedef unsigned char  u8;
typedef unsigned short u16;
typedef signed short   s16;

typedef struct ScriptOperand {
    s16  nType;
    u8   pad_02[6];
} ScriptOperand;

typedef struct ActorTransitionRampCommand {
    ScriptOperand operand[4];
    int  nField20;
    int  framesRemaining;
} ActorTransitionRampCommand;

extern int   func_02025de4(void *scriptContext, ScriptOperand *pOperand);
extern int   func_02025df8(void *scriptContext, ScriptOperand *pOperand);
#if defined(__MWERKS__)
extern void *func_02036240(u16 nEntity);
#define func_02036240Narrow func_02036240
#else
extern void *func_02036240(int nEntity);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02036240Narrow(a0) func_02036240((u16)(a0))
#endif
#if defined(__MWERKS__)
extern void  func_02036198(u16 nEntity, int bEnable, int parameterValue);
#define func_02036198Narrow func_02036198
#else
extern void  func_02036198(int nEntity, int bEnable, int parameterValue);
/* The conversions the CodeWarrior prototype makes at each call. */
#define func_02036198Narrow(a0, a1, a2) func_02036198((u16)(a0), a1, a2)
#endif
extern int   func_02025718(int nMode, int nTotal, int framesRemaining);
extern int   func_020257b0(int nFactor, int startParameter, int targetParameter);
extern void  func_02025e18(void *scriptContext, void *command);

int updateActorTransitionParameterRampCommand_0208cb14(void *scriptContext, ActorTransitionRampCommand *command)
{
    int actorId;
    int rampDurationFrames;
    int startParameter;
    int targetParameter;

    actorId = func_02025de4(scriptContext, &command->operand[0]);
    rampDurationFrames = func_02025de4(scriptContext, &command->operand[3]);
    startParameter = func_02025df8(scriptContext, &command->operand[1]);
    targetParameter = func_02025df8(scriptContext, &command->operand[2]);
    func_02036240Narrow((u16)actorId);
    command->framesRemaining--;
    if (command->framesRemaining == 0) {
        func_02036198Narrow((u16)actorId, 1, targetParameter);
        return 1;
    }
    func_02036198Narrow((u16)actorId, 1, func_020257b0(func_02025718(2, rampDurationFrames, command->framesRemaining), targetParameter, startParameter));
    func_02025e18(scriptContext, command);
    return 0;
}

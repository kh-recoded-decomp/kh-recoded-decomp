extern int ScriptVm_ReadOperandInt(void *p, void *cmd);
extern int ScriptCmd_ReturnValue(void *p, int x);
extern void QueueActorSlotRelease(int slot);

int ScriptCmd_DispatchToHandler(void *arg0, void *arg1) {
    int r = ScriptVm_ReadOperandInt(arg0, arg1);
    QueueActorSlotRelease(ScriptCmd_ReturnValue(arg0, r));
    return 1;
}

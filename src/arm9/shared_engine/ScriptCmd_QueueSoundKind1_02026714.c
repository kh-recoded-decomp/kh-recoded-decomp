extern int ScriptVm_ReadOperandInt(void *, int);
#if defined(__MWERKS__)
extern void SoundMgr_QueueKind1(unsigned char);
#define SoundMgr_QueueKind1Narrow SoundMgr_QueueKind1
#else
extern void SoundMgr_QueueKind1(int);
/* The conversions the CodeWarrior prototype makes at each call. */
#define SoundMgr_QueueKind1Narrow(a0) SoundMgr_QueueKind1((unsigned char)(a0))
#endif

int ScriptCmd_QueueSoundKind1_02026714(void *arg0, int arg1)
{
    SoundMgr_QueueKind1Narrow((unsigned char)ScriptVm_ReadOperandInt(arg0, arg1));
    return 0;
}

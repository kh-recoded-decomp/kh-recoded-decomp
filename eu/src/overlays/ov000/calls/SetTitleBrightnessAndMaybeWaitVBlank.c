extern void SetBrightnessAndSyncMain(int value);
extern void SetSecondaryBrightness(int value);
extern void OS_WaitVBlankIntr(void);

void SetTitleBrightnessAndMaybeWaitVBlank(int value, int waitVBlank)
{
    SetBrightnessAndSyncMain(value);
    SetSecondaryBrightness(value);
    if (waitVBlank == 0) {
        return;
    }
    OS_WaitVBlankIntr();
}

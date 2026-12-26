#include "nitro/types.h"

typedef struct WidgetRoot {
    u8 pad_0000[0x6450];
    u8 fadeTween[0x18];
    u32 fadeUnk0 : 1;
    u32 fadeUnk1 : 1;
    u32 fadeFinished : 1;
#if !defined(__MWERKS__)
    u32 : 0; /* CodeWarrior gives the bit-fields above their whole u32 */
#endif
    u8 pad_646c[0x8];
    u16 allowedDirs;
    u8 pad_6476[0x2];
    u32 touchEnabled : 1;
    u32 dpadEnabled : 1;
} WidgetRoot;

extern void ForEachListElement(WidgetRoot *root);
extern void SampleTweenValue(void *tween, s32 *value);
extern void SetClampedFadeLevel(WidgetRoot *root, int level);
extern BOOL RouteNewTouchToWidget(WidgetRoot *root);
extern void MoveFocusByDpad(WidgetRoot *root, int keys);
extern void UpdateDisplayObjectListImmediate(WidgetRoot *root);
extern void UpdateDisplayObjectListQueued(WidgetRoot *root);

void UpdateWidgetRoot(WidgetRoot *root, u16 keys, BOOL notify, BOOL fireAlarm)
{
    BOOL handled;
    s32 fade;

    fade = 0;
    handled = FALSE;
    ForEachListElement(root);
    if (!root->fadeFinished) {
        SampleTweenValue(root->fadeTween, &fade);
        SetClampedFadeLevel(root, fade >> 12);
    }
    if (root->touchEnabled) {
        handled = RouteNewTouchToWidget(root);
    }
    if (!handled && root->dpadEnabled) {
        MoveFocusByDpad(root, (u16)keys);
    } else {
        root->allowedDirs = 0xF0;
    }
    if (notify) {
        if (fireAlarm) {
            UpdateDisplayObjectListImmediate(root);
        } else {
            UpdateDisplayObjectListQueued(root);
        }
    }
}

typedef struct OverlayObject OverlayObject;
typedef OverlayObject *(*OverlayObjectFactory)(void);
extern OverlayObject *CreateOverlay060Object_02056f52(void);
extern int SetOverlayObjectFactory_02008ca4(OverlayObjectFactory factory);
int func_02008d38(void)
{
    return SetOverlayObjectFactory_02008ca4(CreateOverlay060Object_02056f52);
}

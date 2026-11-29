typedef struct OverlayObject OverlayObject;
typedef OverlayObject *(*OverlayObjectFactory)(void);
extern OverlayObject *CreateOverlay060Object_02056f48(void);
extern int SetOverlayObjectFactory_02008d9c(OverlayObjectFactory factory);
int func_02008ef4(void)
{
    return SetOverlayObjectFactory_02008d9c(CreateOverlay060Object_02056f48);
}

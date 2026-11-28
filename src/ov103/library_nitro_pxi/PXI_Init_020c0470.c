typedef struct MenuScene MenuScene;

extern void PXI_InitFifo(MenuScene *scene);

void PXI_Init_020c0470(MenuScene *scene)
{
    PXI_InitFifo(scene);
}

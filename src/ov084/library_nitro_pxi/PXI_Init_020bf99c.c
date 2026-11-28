typedef struct SelectMenu SelectMenu;

extern void PXI_InitFifo(SelectMenu *menu);

void PXI_Init_020bf99c(SelectMenu *menu)
{
    PXI_InitFifo(menu);
}

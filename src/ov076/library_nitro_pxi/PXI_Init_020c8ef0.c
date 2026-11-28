typedef struct SlotMenu SlotMenu;

extern void PXI_InitFifo(SlotMenu *menu, const void *text);

void PXI_Init_020c8ef0(SlotMenu *menu, const void *text)
{
    PXI_InitFifo(menu, text);
}

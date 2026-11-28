typedef struct SlotMenu SlotMenu;

extern void PXI_InitFifo(SlotMenu *menu);

void PXI_Init_020c5c0c(SlotMenu *menu)
{
    PXI_InitFifo(menu);
}

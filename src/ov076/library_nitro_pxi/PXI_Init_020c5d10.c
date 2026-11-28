typedef struct SlotMenu SlotMenu;

extern void PXI_InitFifo(SlotMenu *menu);

void PXI_Init_020c5d10(SlotMenu *menu)
{
    PXI_InitFifo(menu);
}

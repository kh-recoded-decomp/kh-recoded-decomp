typedef struct SlotMenu SlotMenu;

extern void PXI_InitFifo(SlotMenu *menu);

void PXI_Init_020c5d18(SlotMenu *menu)
{
    PXI_InitFifo(menu);
}

typedef struct ItemScreen ItemScreen;

extern void PXI_InitFifo(ItemScreen *menu, const void *text);

void PXI_Init_020c5f5c(ItemScreen *menu, const void *text)
{
    PXI_InitFifo(menu, text);
}

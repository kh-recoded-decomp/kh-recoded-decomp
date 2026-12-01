typedef struct Ov081State Ov081State;

extern void PXI_InitFifo(Ov081State *state, int slot);

void PXI_Init_020c5458(Ov081State *state, int slot)
{
    PXI_InitFifo(state, slot);
}

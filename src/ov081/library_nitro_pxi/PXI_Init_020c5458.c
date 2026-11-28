typedef struct Ov081State Ov081State;

extern void PXI_InitFifo(Ov081State *state);

void PXI_Init_020c5458(Ov081State *state)
{
    PXI_InitFifo(state);
}

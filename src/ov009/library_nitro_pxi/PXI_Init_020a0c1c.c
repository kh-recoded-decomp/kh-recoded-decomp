typedef struct FieldObject FieldObject;

extern void PXI_InitFifo(FieldObject *object, int state);

void PXI_Init_020a0c1c(FieldObject *object, int state)
{
    PXI_InitFifo(object, state);
}

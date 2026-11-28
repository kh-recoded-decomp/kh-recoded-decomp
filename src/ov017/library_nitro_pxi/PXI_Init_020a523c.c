typedef struct FieldObject FieldObject;

extern void PXI_InitFifo(FieldObject *object);

void PXI_Init_020a523c(FieldObject *object)
{
    PXI_InitFifo(object);
}

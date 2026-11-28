typedef struct FieldObject FieldObject;

extern FieldObject *PXI_InitFifo(FieldObject *object);

FieldObject *PXI_Init_020a5df0(FieldObject *object)
{
    return PXI_InitFifo(object);
}

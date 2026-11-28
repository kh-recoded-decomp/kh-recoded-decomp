typedef struct CollHitRecord CollHitRecord;
typedef struct CollWorld CollWorld;

extern CollHitRecord *PXI_InitFifo(CollWorld *world, const void *params);

CollHitRecord *PXI_Init_02035264(CollWorld *world, const void *params)
{
    return PXI_InitFifo(world, params);
}

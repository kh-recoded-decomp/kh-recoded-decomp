typedef struct TaskObject TaskObject;

extern TaskObject *PXI_InitFifo(TaskObject *task);

TaskObject *PXI_Init_020c2864(TaskObject *task)
{
    return PXI_InitFifo(task);
}

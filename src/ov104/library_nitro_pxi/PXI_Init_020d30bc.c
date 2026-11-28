extern void *PXI_InitFifo();

/* Jumps to its target with all seven arguments (three on the stack) untouched;
   C cannot forward stack arguments with a jump, so the list stays unprototyped. */
void *PXI_Init_020d30bc() {
    return PXI_InitFifo();
}

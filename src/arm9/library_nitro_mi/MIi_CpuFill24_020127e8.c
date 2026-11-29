extern void MI_CpuFill8(void *dest, unsigned int val, unsigned int size);

void MIi_CpuFill24_020127e8(void *dest)
{
    MI_CpuFill8(dest, (unsigned char)0, 0x24);
}

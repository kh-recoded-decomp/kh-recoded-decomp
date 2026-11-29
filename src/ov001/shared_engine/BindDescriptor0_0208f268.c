extern unsigned short Ov008_GetDescriptor0(void *base, unsigned int address);
extern void Ov008_SetWord0And20(void *, int);
void BindDescriptor0_0208f268(void *obj, unsigned int address)
{
    Ov008_SetWord0And20(obj, Ov008_GetDescriptor0(obj, address));
}

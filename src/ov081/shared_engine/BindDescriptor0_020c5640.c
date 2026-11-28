extern int Ov008_GetDescriptor0(int numer, int denom);
extern void Ov008_SetWord0And20(void *, int);
void BindDescriptor0_020c5640(void *obj, int arg1)
{
    Ov008_SetWord0And20(obj, Ov008_GetDescriptor0(obj, arg1));
}

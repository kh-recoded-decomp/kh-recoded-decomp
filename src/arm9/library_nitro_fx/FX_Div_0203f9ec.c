extern int FX_DivAsync(int numer, int denom);
extern int FX_GetDivResult(int value);

int FX_Div_0203f9ec(int numer, int denom) {
    return FX_GetDivResult(FX_DivAsync(numer, denom));
}

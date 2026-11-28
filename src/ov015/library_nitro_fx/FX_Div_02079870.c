extern int FX_DivAsync(int numer, int denom);
extern int FX_GetDivResult(void *dst);

int FX_Div_02079870(int numer, int denom) {
    return FX_GetDivResult(FX_DivAsync(numer, denom));
}

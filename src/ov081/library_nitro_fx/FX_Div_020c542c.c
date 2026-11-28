extern int FX_DivAsync(int numer, int denom);
extern int FX_GetDivResult(int slot);

int FX_Div_020c542c(int numer, int denom) {
    return FX_GetDivResult(FX_DivAsync(numer, denom));
}

extern int Ov012_IsGlobalByte8be1Clear(unsigned int value);
int thumbStep_0206888c(unsigned int value) {
    if (Ov012_IsGlobalByte8be1Clear(value) != 0) return 1;
    return 0;
}

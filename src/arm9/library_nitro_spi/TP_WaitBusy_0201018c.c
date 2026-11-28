extern char data_02059784;

unsigned int TP_WaitBusy_0201018c(unsigned int mask) {
    while (*(volatile unsigned short *)(&data_02059784 + 0x3a) & mask) {
    }
    return mask;
}

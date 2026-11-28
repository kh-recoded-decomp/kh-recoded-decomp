#include "src/overlays/ov002/Ov002SharedFlags.h"

int SetContextCommandFlag(int value)
{
    gContextCommandFlag = (u8)value;
    return value;
}

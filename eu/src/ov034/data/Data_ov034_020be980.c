#include "nitro/types.h"

#pragma explicit_zero_data on

extern u8 data_ov001_020a0101[];

#if !defined(__MWERKS__)
/* These four bytes are small numbers of the table, not an address: they only
   look like the address the symbol has on the DS, which it need not have
   in another build. */
#define data_ov001_020a0101 ((u8 *)0x020A0101)
#endif

void *gResultsMemberBonusValues[30] = {
    (void *)0x09010608,
    (void *)data_ov001_020a0101,
    (void *)0x01010B01,
    (void *)0x0E010C0B,
    (void *)0x05080102,
    (void *)0x02010803,
    (void *)0x0B00050D,
    (void *)0x03050003,
    (void *)0x00020500,
    (void *)0x05010005,
    (void *)0x03050100,
    (void *)0x00020500,
    (void *)0x08010806,
    (void *)0x06070103,
    (void *)0x02010702,
    (void *)0x08010506,
    (void *)0x0B070103,
    (void *)0x01040601,
    (void *)0x0C01040C,
    (void *)0x03080102,
    (void *)0x01010902,
    (void *)0x13020D12,
    (void *)0x090D0203,
    (void *)0x02031002,
    (void *)0x0B00090A,
    (void *)0x03060002,
    (void *)0x01000702,
    (void *)0x06010906,
    (void *)0x001E0101,
    (void *)0x00010F01,
};

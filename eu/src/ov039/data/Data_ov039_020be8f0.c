#include "nitro/types.h"

#pragma explicit_zero_data on

#if defined(__MWERKS__)
extern u8 data_ov034_020beae0[];
extern u8 data_ov034_020bee80[];
extern u8 data_ov034_020bf6a0[];
extern u8 data_ov036_020c4160[];
extern u8 gOv085StateHandlers[];

void *gSecondaryMenuRegistryTail[23] = {
    (void *)data_ov036_020c4160,
    (void *)0x00000053,
    (void *)data_ov034_020bf6a0,
    (void *)0x00000056,
    (void *)gOv085StateHandlers,
    (void *)0x00000058,
    (void *)data_ov034_020bee80,
    (void *)0x0000005A,
    (void *)data_ov034_020beae0,
    (void *)0x0000005C,
    (void *)data_ov034_020beae0,
    (void *)0x0000005E,
    (void *)data_ov034_020beae0,
    (void *)0x00000060,
    (void *)data_ov034_020beae0,
    (void *)0x00000062,
    (void *)data_ov034_020beae0,
    (void *)0x00000064,
    (void *)data_ov034_020beae0,
    (void *)0x00000066,
    (void *)data_ov034_020beae0,
    (void *)0x00000052,
    (void *)data_ov034_020bf6a0,
};
#else
/* As gPrimaryMenuRegistryTail: each descriptor is named in the overlay the
   entry loads, not another overlay's at the same address. */
extern u8 gOv090SecondaryMenuDescriptor[];
extern u8 gOv092SecondaryMenuDescriptor[];
extern u8 gOv094SecondaryMenuDescriptor[];
extern u8 gOv096SecondaryMenuDescriptor[];
extern u8 gOv098SecondaryMenuDescriptor[];
extern u8 gOv100SecondaryMenuDescriptor[];
extern u8 gOv102SecondaryMenuDescriptor[];
extern u8 gOverlay082EntryListDescriptor[];
extern u8 gOverlay088CaptionMenuDescriptor[];
extern u8 gRecordMenuCommandTable[];
extern u8 gScoreScreenDescriptor[];
extern u8 gStatusMenuDescriptor[];

void *gSecondaryMenuRegistryTail[23] = {
    (void *)gStatusMenuDescriptor, /* overlay 73 */
    (void *)0x00000053,
    (void *)gScoreScreenDescriptor, /* overlay 83 */
    (void *)0x00000056,
    (void *)gRecordMenuCommandTable, /* overlay 86 */
    (void *)0x00000058,
    (void *)gOverlay088CaptionMenuDescriptor, /* overlay 88 */
    (void *)0x0000005A,
    (void *)gOv090SecondaryMenuDescriptor, /* overlay 90 */
    (void *)0x0000005C,
    (void *)gOv092SecondaryMenuDescriptor, /* overlay 92 */
    (void *)0x0000005E,
    (void *)gOv094SecondaryMenuDescriptor, /* overlay 94 */
    (void *)0x00000060,
    (void *)gOv096SecondaryMenuDescriptor, /* overlay 96 */
    (void *)0x00000062,
    (void *)gOv098SecondaryMenuDescriptor, /* overlay 98 */
    (void *)0x00000064,
    (void *)gOv100SecondaryMenuDescriptor, /* overlay 100 */
    (void *)0x00000066,
    (void *)gOv102SecondaryMenuDescriptor, /* overlay 102 */
    (void *)0x00000052,
    (void *)gOverlay082EntryListDescriptor, /* overlay 82 */
};
#endif

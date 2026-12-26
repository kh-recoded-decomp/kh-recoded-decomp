#include "nitro/types.h"

#pragma explicit_zero_data on

#if defined(__MWERKS__)
extern u8 data_ov034_020bfca0[];
extern u8 gResultsShopConfiguration[];
extern u8 data_ov036_020c4014[];
extern u8 data_ov036_020c4c60[];
extern u8 data_ov036_020c4fe0[];
extern u8 data_ov036_020c59a0[];
extern u8 data_ov036_020c5cc0[];
extern u8 data_ov036_020c5da0[];
extern u8 data_ov036_020c7da0[];
extern u8 gMatrixMenuHandlers[];
extern u8 gShopMenuDescriptorMiddle[];
extern u8 gReportTopMenuDescriptor[];
extern u8 gItemReportMenuCallbacks[];
extern u8 gItemReportIdentifiers[];
extern u8 gItemReportRecordTables[];
extern u8 gCommandMatrixMenuDescriptor[];
extern u8 gEquipmentMatrixMenuDescriptor[];
extern u8 gOv085InitHandlers[];

void *gPrimaryMenuRegistryTail[37] = {
    (void *)data_ov036_020c59a0,
    (void *)0x0000004B,
    (void *)gMatrixMenuHandlers,
    (void *)0x0000004C,
    (void *)gCommandMatrixMenuDescriptor,
    (void *)0x0000004D,
    (void *)gEquipmentMatrixMenuDescriptor,
    (void *)0x0000004E,
    (void *)data_ov036_020c4fe0,
    (void *)0x0000004F,
    (void *)data_ov036_020c4c60,
    (void *)0x00000050,
    (void *)data_ov036_020c5da0,
    (void *)0x00000054,
    (void *)data_ov034_020bfca0,
    (void *)0x00000055,
    (void *)gOv085InitHandlers,
    (void *)0x00000057,
    (void *)data_ov036_020c7da0,
    (void *)0x00000059,
    (void *)gResultsShopConfiguration,
    (void *)0x0000005B,
    (void *)gReportTopMenuDescriptor,
    (void *)0x0000005D,
    (void *)data_ov036_020c4014,
    (void *)0x0000005F,
    (void *)gItemReportMenuCallbacks,
    (void *)0x00000061,
    (void *)(gItemReportRecordTables + 0x2D8),
    (void *)0x00000063,
    (void *)gShopMenuDescriptorMiddle,
    (void *)0x00000065,
    (void *)(gItemReportIdentifiers + 0xE4),
    (void *)0x00000067,
    (void *)(gResultsShopConfiguration + 0x58),
    (void *)0x00000051,
    (void *)data_ov036_020c5cc0,
};
#else
/* The overlays below share addresses on the DS: here each descriptor is named
   in the overlay the entry loads. The names above are those of another overlay
   at the same address, which is other data where overlays do not overlap. */
extern u8 gRootMenuDefinition[];
extern u8 gMatrixMenuHandlers[];
extern u8 gCommandMatrixMenuDescriptor[];
extern u8 gEquipmentMatrixMenuDescriptor[];
extern u8 gPageMenuDescriptor[];
extern u8 gConfigMenuDescriptor[];
extern u8 gSaveSelectMenuDescriptor[];
extern u8 gTwoChoiceMenuDescriptor[];
extern u8 gOv085InitHandlers[];
extern u8 gSelectionPanelMenuDescriptor[];
extern u8 gEntryCarouselMenuDescriptor[];
extern u8 gReportTopMenuDescriptor[];
extern u8 gTrophyReportMenuDescriptor[];
extern u8 gItemReportMenuCallbacks[];
extern u8 gStoryReportCommandTable[];
extern u8 gEnemyViewerMenuDescriptorHead[];
extern u8 gListSceneDescriptor[];
extern u8 gTheaterMenuDescriptor[];
extern u8 gTutorialMenuDescriptor[];

void *gPrimaryMenuRegistryTail[37] = {
    (void *)gRootMenuDefinition,            /* overlay 74 */
    (void *)0x0000004B,
    (void *)gMatrixMenuHandlers,
    (void *)0x0000004C,
    (void *)gCommandMatrixMenuDescriptor,
    (void *)0x0000004D,
    (void *)gEquipmentMatrixMenuDescriptor,
    (void *)0x0000004E,
    (void *)gPageMenuDescriptor,            /* 78 */
    (void *)0x0000004F,
    (void *)gConfigMenuDescriptor,          /* 79 */
    (void *)0x00000050,
    (void *)gSaveSelectMenuDescriptor,      /* 80 */
    (void *)0x00000054,
    (void *)gTwoChoiceMenuDescriptor,       /* 84 */
    (void *)0x00000055,
    (void *)gOv085InitHandlers,
    (void *)0x00000057,
    (void *)gSelectionPanelMenuDescriptor,  /* 87 */
    (void *)0x00000059,
    (void *)gEntryCarouselMenuDescriptor,   /* 89 */
    (void *)0x0000005B,
    (void *)gReportTopMenuDescriptor,
    (void *)0x0000005D,
    (void *)gTrophyReportMenuDescriptor,    /* 93 */
    (void *)0x0000005F,
    (void *)gItemReportMenuCallbacks,
    (void *)0x00000061,
    (void *)gStoryReportCommandTable,       /* 97 */
    (void *)0x00000063,
    (void *)gEnemyViewerMenuDescriptorHead, /* 99 */
    (void *)0x00000065,
    (void *)gListSceneDescriptor,           /* 101 */
    (void *)0x00000067,
    (void *)gTheaterMenuDescriptor,         /* 103 */
    (void *)0x00000051,
    (void *)gTutorialMenuDescriptor,        /* 81 */
};
#endif

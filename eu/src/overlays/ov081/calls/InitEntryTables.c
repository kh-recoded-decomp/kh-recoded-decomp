#include "nitro/types.h"

typedef struct ValueEntry {
    u8 kind;
    u8 value;
} ValueEntry;

typedef struct BreakEntry {
    u8 kind;
} BreakEntry;

typedef struct ListEntry {
    u8 kind;
    u8 count;
    u8 pad_02[2];
    u8 *ids;
} ListEntry;

extern ListEntry CreateIdList(int count, ...);
extern void CopyEntryLists(void *state, ...);

static inline ValueEntry MakeValueEntry(u8 value)
{
    ValueEntry entry;
    entry.kind = 0;
    entry.value = value;
    return entry;
}

static inline BreakEntry MakeBreakEntry(void)
{
    BreakEntry entry;
    entry.kind = 2;
    return entry;
}

void InitEntryTables(void *state)
{
#if defined(__MWERKS__)
    CopyEntryLists(state,
        &MakeBreakEntry(),
        &MakeValueEntry(0x02),
        &MakeValueEntry(0x03),
        &MakeValueEntry(0x04),
        &MakeValueEntry(0x05),
        &MakeValueEntry(0x06),
        &MakeValueEntry(0x07),
        &MakeValueEntry(0x08),
        &MakeValueEntry(0x09),
        &MakeValueEntry(0x0a),
        &MakeBreakEntry(),
        &MakeValueEntry(0x0b),
        &CreateIdList(2, 0x0c, 0x0d),
        &MakeValueEntry(0x0e),
        &CreateIdList(2, 0x0f, 0x10),
        &MakeBreakEntry(),
        &CreateIdList(2, 0x11, 0x12),
        &MakeValueEntry(0x13),
        &MakeValueEntry(0x14),
        &MakeValueEntry(0x15),
        &MakeValueEntry(0x16),
        &MakeBreakEntry(),
        &MakeValueEntry(0x17),
        &MakeValueEntry(0x18),
        &MakeValueEntry(0x19),
        &MakeValueEntry(0x1a),
        &MakeValueEntry(0x1b),
        &MakeValueEntry(0x1c),
        &MakeValueEntry(0x1d),
        &MakeValueEntry(0x1e),
        &MakeValueEntry(0x1f),
        &MakeValueEntry(0x20),
        &MakeValueEntry(0x21),
        &MakeValueEntry(0x22),
        &MakeValueEntry(0x23),
        &MakeBreakEntry(),
        &MakeValueEntry(0x24),
        &MakeValueEntry(0x25),
        &MakeValueEntry(0x26),
        &MakeValueEntry(0x27),
        &MakeValueEntry(0x28),
        &MakeValueEntry(0x29),
        &MakeBreakEntry(),
        &MakeValueEntry(0x2a),
        &MakeValueEntry(0x2b),
        &CreateIdList(2, 0x2c, 0x2d),
        &CreateIdList(2, 0x2e, 0x2f),
        &MakeValueEntry(0x30),
        &MakeValueEntry(0x31),
        &MakeValueEntry(0x32),
        &MakeValueEntry(0x33),
        &MakeValueEntry(0x34),
        &MakeBreakEntry(),
        &MakeValueEntry(0x35),
        &MakeValueEntry(0x36),
        &MakeValueEntry(0x37),
        &MakeValueEntry(0x38),
        &MakeBreakEntry(),
        &MakeValueEntry(0x39),
        &MakeValueEntry(0x3a),
        &MakeValueEntry(0x3b),
        &MakeValueEntry(0x3c),
        &MakeValueEntry(0x3d),
        &MakeBreakEntry(),
        &MakeValueEntry(0x3e),
        &CreateIdList(2, 0x3f, 0x40),
        &MakeValueEntry(0x41),
        &MakeValueEntry(0x42),
        &MakeValueEntry(0x43),
        &MakeValueEntry(0x44),
        &MakeValueEntry(0x45),
        &MakeValueEntry(0x46),
        &MakeValueEntry(0x47),
        &MakeBreakEntry(),
        &CreateIdList(2, 0x48, 0x49),
        &MakeValueEntry(0x4a),
        &MakeValueEntry(0x4b),
        &CreateIdList(2, 0x4d, 0x4e),
        &CreateIdList(5, 0x4f, 0x50, 0x51, 0x52, 0x53),
        &CreateIdList(4, 0x54, 0x55, 0x56, 0x57),
        &CreateIdList(3, 0x58, 0x59, 0x5a),
        &CreateIdList(4, 0x5b, 0x5c, 0x5d, 0x5e),
        &CreateIdList(3, 0x5f, 0x60, 0x61),
        &CreateIdList(16, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71),
        &MakeValueEntry(0x72),
        &MakeValueEntry(0x73),
        &CreateIdList(2, 0x74, 0x75),
        &CreateIdList(2, 0x76, 0x77),
        &MakeValueEntry(0x78),
        &MakeValueEntry(0x79),
        &CreateIdList(3, 0x7a, 0x7b, 0x7c),
        &CreateIdList(2, 0x7d, 0x7e),
        &MakeValueEntry(0x7f),
        &CreateIdList(3, 0x80, 0x81, 0x82),
        &MakeBreakEntry(),
        &MakeValueEntry(0x83),
        &MakeValueEntry(0x84),
        &MakeValueEntry(0x85),
        &MakeValueEntry(0x86),
        &MakeValueEntry(0x87),
        &MakeValueEntry(0x88),
        &CreateIdList(2, 0x89, 0x8a),
        &MakeValueEntry(0x8b),
        &MakeValueEntry(0x8c),
        &MakeBreakEntry(),
        &MakeValueEntry(0x8d),
        &MakeValueEntry(0x8e),
        &MakeValueEntry(0x8f),
        &MakeValueEntry(0x90),
        &MakeValueEntry(0x91));
#else
    /* Named storage for the entries the CodeWarrior branch passes by address. */
    BreakEntry entry0 = MakeBreakEntry();
    ValueEntry entry1 = MakeValueEntry(0x02);
    ValueEntry entry2 = MakeValueEntry(0x03);
    ValueEntry entry3 = MakeValueEntry(0x04);
    ValueEntry entry4 = MakeValueEntry(0x05);
    ValueEntry entry5 = MakeValueEntry(0x06);
    ValueEntry entry6 = MakeValueEntry(0x07);
    ValueEntry entry7 = MakeValueEntry(0x08);
    ValueEntry entry8 = MakeValueEntry(0x09);
    ValueEntry entry9 = MakeValueEntry(0x0a);
    BreakEntry entry10 = MakeBreakEntry();
    ValueEntry entry11 = MakeValueEntry(0x0b);
    ListEntry entry12 = CreateIdList(2, 0x0c, 0x0d);
    ValueEntry entry13 = MakeValueEntry(0x0e);
    ListEntry entry14 = CreateIdList(2, 0x0f, 0x10);
    BreakEntry entry15 = MakeBreakEntry();
    ListEntry entry16 = CreateIdList(2, 0x11, 0x12);
    ValueEntry entry17 = MakeValueEntry(0x13);
    ValueEntry entry18 = MakeValueEntry(0x14);
    ValueEntry entry19 = MakeValueEntry(0x15);
    ValueEntry entry20 = MakeValueEntry(0x16);
    BreakEntry entry21 = MakeBreakEntry();
    ValueEntry entry22 = MakeValueEntry(0x17);
    ValueEntry entry23 = MakeValueEntry(0x18);
    ValueEntry entry24 = MakeValueEntry(0x19);
    ValueEntry entry25 = MakeValueEntry(0x1a);
    ValueEntry entry26 = MakeValueEntry(0x1b);
    ValueEntry entry27 = MakeValueEntry(0x1c);
    ValueEntry entry28 = MakeValueEntry(0x1d);
    ValueEntry entry29 = MakeValueEntry(0x1e);
    ValueEntry entry30 = MakeValueEntry(0x1f);
    ValueEntry entry31 = MakeValueEntry(0x20);
    ValueEntry entry32 = MakeValueEntry(0x21);
    ValueEntry entry33 = MakeValueEntry(0x22);
    ValueEntry entry34 = MakeValueEntry(0x23);
    BreakEntry entry35 = MakeBreakEntry();
    ValueEntry entry36 = MakeValueEntry(0x24);
    ValueEntry entry37 = MakeValueEntry(0x25);
    ValueEntry entry38 = MakeValueEntry(0x26);
    ValueEntry entry39 = MakeValueEntry(0x27);
    ValueEntry entry40 = MakeValueEntry(0x28);
    ValueEntry entry41 = MakeValueEntry(0x29);
    BreakEntry entry42 = MakeBreakEntry();
    ValueEntry entry43 = MakeValueEntry(0x2a);
    ValueEntry entry44 = MakeValueEntry(0x2b);
    ListEntry entry45 = CreateIdList(2, 0x2c, 0x2d);
    ListEntry entry46 = CreateIdList(2, 0x2e, 0x2f);
    ValueEntry entry47 = MakeValueEntry(0x30);
    ValueEntry entry48 = MakeValueEntry(0x31);
    ValueEntry entry49 = MakeValueEntry(0x32);
    ValueEntry entry50 = MakeValueEntry(0x33);
    ValueEntry entry51 = MakeValueEntry(0x34);
    BreakEntry entry52 = MakeBreakEntry();
    ValueEntry entry53 = MakeValueEntry(0x35);
    ValueEntry entry54 = MakeValueEntry(0x36);
    ValueEntry entry55 = MakeValueEntry(0x37);
    ValueEntry entry56 = MakeValueEntry(0x38);
    BreakEntry entry57 = MakeBreakEntry();
    ValueEntry entry58 = MakeValueEntry(0x39);
    ValueEntry entry59 = MakeValueEntry(0x3a);
    ValueEntry entry60 = MakeValueEntry(0x3b);
    ValueEntry entry61 = MakeValueEntry(0x3c);
    ValueEntry entry62 = MakeValueEntry(0x3d);
    BreakEntry entry63 = MakeBreakEntry();
    ValueEntry entry64 = MakeValueEntry(0x3e);
    ListEntry entry65 = CreateIdList(2, 0x3f, 0x40);
    ValueEntry entry66 = MakeValueEntry(0x41);
    ValueEntry entry67 = MakeValueEntry(0x42);
    ValueEntry entry68 = MakeValueEntry(0x43);
    ValueEntry entry69 = MakeValueEntry(0x44);
    ValueEntry entry70 = MakeValueEntry(0x45);
    ValueEntry entry71 = MakeValueEntry(0x46);
    ValueEntry entry72 = MakeValueEntry(0x47);
    BreakEntry entry73 = MakeBreakEntry();
    ListEntry entry74 = CreateIdList(2, 0x48, 0x49);
    ValueEntry entry75 = MakeValueEntry(0x4a);
    ValueEntry entry76 = MakeValueEntry(0x4b);
    ListEntry entry77 = CreateIdList(2, 0x4d, 0x4e);
    ListEntry entry78 = CreateIdList(5, 0x4f, 0x50, 0x51, 0x52, 0x53);
    ListEntry entry79 = CreateIdList(4, 0x54, 0x55, 0x56, 0x57);
    ListEntry entry80 = CreateIdList(3, 0x58, 0x59, 0x5a);
    ListEntry entry81 = CreateIdList(4, 0x5b, 0x5c, 0x5d, 0x5e);
    ListEntry entry82 = CreateIdList(3, 0x5f, 0x60, 0x61);
    ListEntry entry83 = CreateIdList(16, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f, 0x70, 0x71);
    ValueEntry entry84 = MakeValueEntry(0x72);
    ValueEntry entry85 = MakeValueEntry(0x73);
    ListEntry entry86 = CreateIdList(2, 0x74, 0x75);
    ListEntry entry87 = CreateIdList(2, 0x76, 0x77);
    ValueEntry entry88 = MakeValueEntry(0x78);
    ValueEntry entry89 = MakeValueEntry(0x79);
    ListEntry entry90 = CreateIdList(3, 0x7a, 0x7b, 0x7c);
    ListEntry entry91 = CreateIdList(2, 0x7d, 0x7e);
    ValueEntry entry92 = MakeValueEntry(0x7f);
    ListEntry entry93 = CreateIdList(3, 0x80, 0x81, 0x82);
    BreakEntry entry94 = MakeBreakEntry();
    ValueEntry entry95 = MakeValueEntry(0x83);
    ValueEntry entry96 = MakeValueEntry(0x84);
    ValueEntry entry97 = MakeValueEntry(0x85);
    ValueEntry entry98 = MakeValueEntry(0x86);
    ValueEntry entry99 = MakeValueEntry(0x87);
    ValueEntry entry100 = MakeValueEntry(0x88);
    ListEntry entry101 = CreateIdList(2, 0x89, 0x8a);
    ValueEntry entry102 = MakeValueEntry(0x8b);
    ValueEntry entry103 = MakeValueEntry(0x8c);
    BreakEntry entry104 = MakeBreakEntry();
    ValueEntry entry105 = MakeValueEntry(0x8d);
    ValueEntry entry106 = MakeValueEntry(0x8e);
    ValueEntry entry107 = MakeValueEntry(0x8f);
    ValueEntry entry108 = MakeValueEntry(0x90);
    ValueEntry entry109 = MakeValueEntry(0x91);

    CopyEntryLists(state,
        &entry0, &entry1, &entry2, &entry3, &entry4, &entry5, &entry6, &entry7,
        &entry8, &entry9, &entry10, &entry11, &entry12, &entry13, &entry14, &entry15,
        &entry16, &entry17, &entry18, &entry19, &entry20, &entry21, &entry22, &entry23,
        &entry24, &entry25, &entry26, &entry27, &entry28, &entry29, &entry30, &entry31,
        &entry32, &entry33, &entry34, &entry35, &entry36, &entry37, &entry38, &entry39,
        &entry40, &entry41, &entry42, &entry43, &entry44, &entry45, &entry46, &entry47,
        &entry48, &entry49, &entry50, &entry51, &entry52, &entry53, &entry54, &entry55,
        &entry56, &entry57, &entry58, &entry59, &entry60, &entry61, &entry62, &entry63,
        &entry64, &entry65, &entry66, &entry67, &entry68, &entry69, &entry70, &entry71,
        &entry72, &entry73, &entry74, &entry75, &entry76, &entry77, &entry78, &entry79,
        &entry80, &entry81, &entry82, &entry83, &entry84, &entry85, &entry86, &entry87,
        &entry88, &entry89, &entry90, &entry91, &entry92, &entry93, &entry94, &entry95,
        &entry96, &entry97, &entry98, &entry99, &entry100, &entry101, &entry102, &entry103,
        &entry104, &entry105, &entry106, &entry107, &entry108, &entry109);
#endif
}

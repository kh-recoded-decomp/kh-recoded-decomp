#include "nitro/types.h"
#include "nnsys/g2d.h"

typedef struct {
    u8 pad_00[0x10];
    NNSG2dTextCanvas txn;
} TextLayer;

extern int g_textTagColors_02056ae0[2];
extern u8 data_02056ae0[];

#if defined(__MWERKS__)
extern void HandleTextTag_02001254(u16 tag, NNSG2dTagCallbackInfo *info);
#define HandleTextTag_02001254Narrow HandleTextTag_02001254
#else
extern void HandleTextTag_02001254(int tag, NNSG2dTagCallbackInfo *info);
/* The conversions the CodeWarrior prototype makes at each call. */
#define HandleTextTag_02001254Narrow(a0, a1) HandleTextTag_02001254((u16)(a0), a1)
#endif
extern void DrawNnsG2dText_02017ff0(const NNSG2dTextCanvas *pTxn, int x, int y, int cl, const void *txt, NNSG2dTagCallback cbFunc, void *cbParam, NNSiG2dTextDirection d);

static inline NNSiG2dTextDirection GetTextDirection(const NNSG2dFont *font)
{
    NNSiG2dTextDirection dir = {0, 0};

    switch (font->pRes->pGlyph->flags) {
    case 0:
    case 7:
        dir.x = 1;
        break;
    case 1:
    case 2:
        dir.y = 1;
        break;
    case 3:
    case 4:
        dir.x = -1;
        break;
    case 5:
    case 6:
        dir.y = -1;
        break;
    }
    return dir;
}

void DrawTextColored_02001668(TextLayer *obj, int x, int y, int color, int altColor, const u16 *text)
{
    g_textTagColors_02056ae0[0] = color;
    g_textTagColors_02056ae0[1] = altColor;
    DrawNnsG2dText_02017ff0(&obj->txn, x, y, (u8)color, text, HandleTextTag_02001254, data_02056ae0, GetTextDirection(obj->txn.pFont));
}

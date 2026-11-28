typedef unsigned char u8;
typedef unsigned int u32;

/* The reader table is the game's own: C functions taking `this` first, with two
   destructor slots (+0 complete, +4 deleting) ahead of Seek, as CodeWarrior and
   the Itanium C++ ABI lay out a virtual destructor. MSVC uses one slot and
   __thiscall, so it gets the slots and the calling convention spelled out. */
#if defined(_MSC_VER)
#define MOBICLIP_CALL __cdecl
#else
#define MOBICLIP_CALL
#endif

class MobiClipReaderRef {
public:
#if defined(_MSC_VER)
    virtual void MOBICLIP_CALL DestroyComplete();
    virtual void MOBICLIP_CALL DestroyDeleting();
#else
    virtual ~MobiClipReaderRef();
#endif
    virtual int MOBICLIP_CALL Seek(u32 nOffset);
    virtual int MOBICLIP_CALL Read(void *pDest, u32 nSize);
    virtual int MOBICLIP_CALL v10();
    virtual int MOBICLIP_CALL v14();
    virtual void MOBICLIP_CALL Close();
};

struct MobiClipDecoder {
    MobiClipReaderRef *pReader;
    u8 pad0004[0x34 - 4];
    void *pFrameState;
    u8 pad0038[0x58 - 0x38];
    void *pAudioTracks;
    void **apLuma;
    void **apChroma;
    void **apPlanes;
    void *pScaleLuma;
    void *pScaleChroma;
    void *apScratch[2];
    u8 pad0078[0x94 - 0x78];
    void *pIndex;
    u8 pad0098[0xa8 - 0x98];
    u32 nSlots;
};

extern "C" {

extern void func_ov022_020a7a0c(void *pBlock);

void releaseMovieDecodeContext_020a99dc(MobiClipDecoder *pDecoder)
{
    u32 i;
    int j;

    if (pDecoder->pReader != 0) {
        pDecoder->pReader->Close();
#if defined(_MSC_VER)
        pDecoder->pReader->DestroyDeleting();
#else
        delete pDecoder->pReader;
#endif
    }

    func_ov022_020a7a0c(pDecoder->pFrameState);

    if (pDecoder->apLuma != 0) {
        for (i = 0; i < pDecoder->nSlots; i++) {
            func_ov022_020a7a0c(pDecoder->apLuma[i]);
        }
        func_ov022_020a7a0c(pDecoder->apLuma);
    }
    if (pDecoder->apChroma != 0) {
        for (i = 0; i < pDecoder->nSlots; i++) {
            func_ov022_020a7a0c(pDecoder->apChroma[i]);
        }
        func_ov022_020a7a0c(pDecoder->apChroma);
    }
    if (pDecoder->apPlanes != 0) {
        func_ov022_020a7a0c(pDecoder->apPlanes);
    }
    if (pDecoder->pScaleLuma != 0) {
        func_ov022_020a7a0c(pDecoder->pScaleLuma);
    }
    if (pDecoder->pScaleChroma != 0) {
        func_ov022_020a7a0c(pDecoder->pScaleChroma);
    }
    for (j = 0; j < 2; j++) {
        if (pDecoder->apScratch[j] != 0) {
            func_ov022_020a7a0c(pDecoder->apScratch[j]);
        }
        pDecoder->apScratch[j] = 0;
    }
    if (pDecoder->pIndex != 0) {
        func_ov022_020a7a0c(pDecoder->pIndex);
    }
    if (pDecoder->pAudioTracks != 0) {
        func_ov022_020a7a0c(pDecoder->pAudioTracks);
    }

    pDecoder->pReader = 0;
    pDecoder->apLuma = 0;
    pDecoder->apChroma = 0;
    pDecoder->pScaleLuma = 0;
    pDecoder->pScaleChroma = 0;
    pDecoder->apPlanes = 0;
    pDecoder->pAudioTracks = 0;
    pDecoder->pIndex = 0;
}

}

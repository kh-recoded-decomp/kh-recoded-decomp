typedef unsigned int u32;

struct MobiClipReaderRaw {
    const void *pVtable;
    u32 fileSize;
    u32 filePosition;
    void *fileContext;
    u32 stateWord;
};

/* The reader table is the game's own: C functions taking `this` first, with two
   destructor slots (+0 complete, +4 deleting) ahead of Seek, as CodeWarrior and
   the Itanium C++ ABI lay out a virtual destructor. MSVC uses one slot and
   __thiscall, so it gets the slots and the calling convention spelled out. */
#if defined(_MSC_VER)
#define MOBICLIP_CALL __cdecl
#else
#define MOBICLIP_CALL
#endif

class MobiClipReader {
public:
#if defined(_MSC_VER)
    virtual void MOBICLIP_CALL DestroyComplete();
    virtual void MOBICLIP_CALL DestroyDeleting();
#else
    virtual ~MobiClipReader();
#endif
};

extern "C" {

extern int data_ov022_020b7d28;
extern int data_ov022_020b7d4c;

extern void *func_ov022_020aa118(u32 nSize);
extern void *func_ov022_020a93d4(u32 nSize);
extern void func_ov022_020a93e0(void *pBlock);
extern int func_ov022_020aa130(void *pReader, void *pFile);
extern void *func_ov022_020a93ec(void *pBlock);
extern int func_ov022_020a9170(void *pStream, void *pReader, int slotCount);
extern void func_ov022_020a941c(void *pStream);

void *createMovieStream_020a91a0(void *pFile, int slotCount)
{
    MobiClipReaderRaw *pReader;
    void *pStream;

    pReader = (MobiClipReaderRaw *)func_ov022_020aa118(0x14);
    if (pReader != 0) {
        pReader->pVtable = &data_ov022_020b7d28;
        pReader->fileSize = 0;
        pReader->filePosition = 0;
        pReader->pVtable = &data_ov022_020b7d4c;
    }
    if (pReader == 0) {
        return 0;
    }

    if (func_ov022_020aa130(pReader, pFile) == 0) {
#if defined(_MSC_VER)
        ((MobiClipReader *)pReader)->DestroyDeleting();
#else
        delete (MobiClipReader *)pReader;
#endif
        return 0;
    }

    pStream = func_ov022_020a93d4(0xd8);
    if (pStream != 0) {
        pStream = func_ov022_020a93ec(pStream);
    }
    if (func_ov022_020a9170(pStream, pReader, slotCount) == 0) {
        if (pStream != 0) {
            func_ov022_020a941c(pStream);
            func_ov022_020a93e0(pStream);
        }
        return 0;
    }
    return pStream;
}

}

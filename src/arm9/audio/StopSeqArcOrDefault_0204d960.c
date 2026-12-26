#include "nitro/types.h"

extern u8 *g_soundWork_0206084c;
#if defined(__MWERKS__)
extern void func_0201d53c(int seqArcNo);
#else
extern void func_0201d53c(int seqArcNo, int index, int fadeFrame);
#endif

#if defined(__MWERKS__)
void StopSeqArcOrDefault_0204d960(int seqArcNo)
{
#else /* the other two stay in their registers on the DS */
void StopSeqArcOrDefault_0204d960(int seqArcNo, int index, int fadeFrame)
{
#endif
    if (seqArcNo == 0) {
        seqArcNo = *(int *)(g_soundWork_0206084c + 0xa4);
    }
#if defined(__MWERKS__)
    func_0201d53c(seqArcNo);
#else
    func_0201d53c(seqArcNo, index, fadeFrame);
#endif
}

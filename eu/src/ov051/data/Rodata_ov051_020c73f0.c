#include "nitro/types.h"

#if defined(__MWERKS__)
extern void RegisterOverlay053ActorFactory(void);
#else
/* The entry loads overlay 54 (gSelectionOverlayIds): on the DS its function
   shares its address with overlay 53's, which other linkers keep apart. */
extern void RegisterOverlay054ActorFactory(void);
#define RegisterOverlay053ActorFactory RegisterOverlay054ActorFactory
#endif
extern void RegisterOverlay055EntityFactory(void);
extern void RegisterOverlay057EntityFactory(void);

void *const gSelectionOverlayInitializers[12] = {
    (void *)RegisterOverlay053ActorFactory,
    NULL,
    NULL,
    NULL,
    (void *)RegisterOverlay055EntityFactory,
    NULL,
    NULL,
    NULL,
    (void *)RegisterOverlay057EntityFactory,
    NULL,
    NULL,
    NULL,
};

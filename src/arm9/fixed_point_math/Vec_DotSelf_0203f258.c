#include "nitro/fx_types.h"

extern fx32 VEC_DotProduct_01ff9e6c(const VecFx32 *a, const VecFx32 *b);

fx32 Vec_DotSelf_0203f258(const VecFx32 *v)
{
    return VEC_DotProduct_01ff9e6c(v, v);
}

#ifndef NFOC_TRANSFORMS_H
#define NFOC_TRANSFORMS_H

#include "nfoc/nfoc_types.h"

nfoc_status_t nfoc_clarke_fwd(const nfoc_abc_t *in, nfoc_ab_t *out);
nfoc_status_t nfoc_clarke_inv(const nfoc_ab_t *in, nfoc_abc_t *out);

#endif /* NFOC_TRANSFORMS_H */

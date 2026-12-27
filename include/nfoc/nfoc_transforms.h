#ifndef NFOC_TRANSFORMS_H
#define NFOC_TRANSFORMS_H

#include "nfoc/nfoc_types.h"

typedef struct
{
    nfoc_real_t sin_theta;
    nfoc_real_t cos_theta;
} nfoc_trig_t;


nfoc_status_t nfoc_clarke_fwd(const nfoc_abc_t *in, nfoc_al_be_t *out);
nfoc_status_t nfoc_clarke_inv(const nfoc_al_be_t *in, nfoc_abc_t *out);
nfoc_status_t nfoc_park_fwd(const nfoc_al_be_t *in, nfoc_trig_t *trig, nfoc_dq_t *out);
nfoc_status_t nfoc_park_inv(const nfoc_dq_t *in, nfoc_trig_t *trig, nfoc_al_be_t *out);

#endif /* NFOC_TRANSFORMS_H */

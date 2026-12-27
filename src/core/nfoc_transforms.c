#include "nfoc/nfoc_transforms.h"

#include <math.h>
#include <stddef.h>

#define INV_SQRT3	(0.57735026918962576450f)
#define SQRT3_OVER2	(0.86602540378443864676f)
#define TWO_THIRDS	(0.66666666666666666667f)

static bool nfoc_is_finite_real(nfoc_real_t x)
{
	return isfinite(x) != 0;
}

nfoc_status_t nfoc_clarke_fwd(const nfoc_abc_t *in, nfoc_al_be_t *out)
{
	if ((in == NULL) || (out == NULL)) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(in->a) || !nfoc_is_finite_real(in->b) || !nfoc_is_finite_real(in->c))
	{
		return NFOC_ERR_NAN_OR_INF;
	}

	// Amplitude Invariant Clarke Transform (2/3 scaling)
	out->alpha = TWO_THIRDS * (in->a - (0.5f * in->b) - (0.5f * in->c));
	out->beta = INV_SQRT3 * (in->b - in->c);
	
	return NFOC_OK;
}

nfoc_status_t nfoc_clarke_inv(const nfoc_al_be_t *in, nfoc_abc_t *out)
{
	if ((in == NULL) || (out == NULL)) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(in->alpha) || !nfoc_is_finite_real(in->beta)) return NFOC_ERR_NAN_OR_INF;

	// Amplitude Invariant Inverse Clarke Transform
	out->a = in->alpha;
	out->b = (-0.5f * in->alpha) + (SQRT3_OVER2 * in->beta);
	out->c = (-0.5f * in->alpha) - (SQRT3_OVER2 * in->beta);
	// forces zero sum even if current-sensors have zero-sequence offset

	return NFOC_OK;
}

nfoc_status_t nfoc_park_fwd(const nfoc_al_be_t *in, nfoc_trig_t *trig, nfoc_dq_t *out)
{
	if (in == NULL || 
		trig == NULL || 
		out == NULL) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(in->alpha) || 
		!nfoc_is_finite_real(in->beta) ||
		!nfoc_is_finite_real(trig->sin_theta) ||
		!nfoc_is_finite_real(trig->cos_theta)) return NFOC_ERR_NAN_OR_INF;

	// dq projection (flux-aligned)
	out->d = (in->alpha * trig->cos_theta) + (in->beta * trig->sin_theta);
	out->q = (-in->alpha * trig->sin_theta) + (in->beta * trig->cos_theta);

	return NFOC_OK;
}

nfoc_status_t nfoc_park_inv(const nfoc_dq_t *in, nfoc_trig_t *trig, nfoc_al_be_t *out)
{
	if (in == NULL || 
		trig == NULL || 
		out == NULL) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(in->d) || 
		!nfoc_is_finite_real(in->q) ||
		!nfoc_is_finite_real(trig->sin_theta) ||
		!nfoc_is_finite_real(trig->cos_theta)) return NFOC_ERR_NAN_OR_INF;

	out->alpha = (in->d * trig->cos_theta) - (in->q * trig->sin_theta);
	out->beta = (in->d * trig->sin_theta) + (in->q * trig->cos_theta);

	return NFOC_OK;
}


#include "nfoc/nfoc_saturation.h"

#include <math.h>
#include <stddef.h>

static bool nfoc_is_finite_real(nfoc_real_t x)
{
	return isfinite(x) != 0;
}

// overflow/underflow-safe 2D Euclidean norm
static nfoc_real_t nfoc_hypot2_safe(nfoc_real_t a, nfoc_real_t b)
{
	const nfoc_real_t abs_a = fabsf(a);
	const nfoc_real_t abs_b = fabsf(b);
	const nfoc_real_t max_ab = (abs_a > abs_b) ? abs_a : abs_b;
	nfoc_real_t ratio;

	if (max_ab == 0.0f) return 0.0f;

	if (abs_a < abs_b)
	{
		ratio = abs_a / abs_b;
		// b * (sqrt(1 + (a/b)^2))
		return abs_b * sqrtf(1.0f + (ratio * ratio));
	}

	ratio = abs_b / abs_a;
	return abs_a * sqrtf(1.0f + (ratio * ratio));
}

nfoc_status_t nfoc_limit_voltage_circle(const nfoc_vcircle_config_t *cfg, nfoc_dq_t in_dq, nfoc_dq_t *out_dq, bool *was_limited)
{
	nfoc_real_t norm;

	if ((cfg == NULL) || (out_dq == NULL)) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(cfg->v_max) ||
	    !nfoc_is_finite_real(in_dq.d) ||
	    !nfoc_is_finite_real(in_dq.q)) return NFOC_ERR_NAN_OR_INF;

	if (cfg->v_max < 0.0f) return NFOC_ERR_OUT_OF_RANGE;

	norm = nfoc_hypot2_safe(in_dq.d, in_dq.q);

	if (cfg->v_max == 0.0f)
	{
		out_dq->d = 0.0f;
		out_dq->q = 0.0f;

		// if input norm = 0.0f, vector is alr at origin thus no magnitude clipping occurs
		if (was_limited != NULL) *was_limited = (norm > 0.0f);

		return NFOC_OK;
	}

	if (norm > cfg->v_max)
	{
		const nfoc_real_t scale_factor = (norm > 0.0f) ? (cfg->v_max / norm) : 0.0f;
		out_dq->d = in_dq.d * scale_factor;
		out_dq->q = in_dq.q * scale_factor;

		if (was_limited != NULL) *was_limited = true;
	}
	else
	{
		*out_dq = in_dq;
		if (was_limited != NULL) *was_limited = false;
	}

	return NFOC_OK;
}

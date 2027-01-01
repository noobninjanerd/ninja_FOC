#include "nfoc/nfoc_SVPWM.h"
#include "nfoc/nfoc_transforms.h"
#include "nfoc/nfoc_constants.h"

#include <math.h>
#include <stddef.h>

static bool nfoc_is_finite_real(nfoc_real_t x)
{
	return isfinite(x) != 0;
}

static nfoc_real_t nfoc_clamp01(nfoc_real_t x)
{
	if (x < 0.0f) return 0.0f;
	if (x > 1.0f) return 1.0f;

	return x;
}

nfoc_status_t nfoc_SVPWM_compute(const nfoc_SVPWM_config_t *cfg, nfoc_al_be_t v_al_be, nfoc_SVPWM_out_t *out)
{
	nfoc_abc_t v_abc;
	nfoc_real_t v_min, v_max, v_offset;
	nfoc_real_t d_a, d_b, d_c;
	nfoc_real_t d_min, d_max, span;
	uint8_t sector = 0U;

	if ((cfg == NULL) || (out == NULL)) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(cfg->v_dc) ||
	    !nfoc_is_finite_real(v_al_be.alpha) ||
	    !nfoc_is_finite_real(v_al_be.beta)) return NFOC_ERR_NAN_OR_INF;

	if (cfg->v_dc <= 0.0f) return NFOC_ERR_OUT_OF_RANGE;

	// Inverse-Clarke
	nfoc_clarke_inv(&v_al_be, &v_abc);
	
	// Sector Determination from alpha-beta angles
	{
		const nfoc_real_t angle = atan2f(v_al_be.beta, v_al_be.alpha);
		// atan2f(0.0f, 0.0f) is 0.0f (or -0.0f depending on sign)
		// Which is sector = 1U

		const nfoc_real_t shifted = (angle < 0.0f) ? (angle + 2.0f * NFOC_PI) : angle;
		sector = (uint8_t)(floorf(shifted / (NFOC_PI / 3.0f)) + 1.0f);

		if (sector < 1U) 
		{
			sector = 1U;
		} else if (sector > 6U)
		{
			sector = 6U;
		}
	}

	// Symmetric min/max zero-sequence centering 
	v_min = v_abc.a;
	if (v_abc.b < v_min) v_min = v_abc.b;
	if (v_abc.c < v_min) v_min = v_abc.c;

	v_max = v_abc.a; 
	if (v_abc.b > v_max) v_max = v_abc.b;
	if (v_abc.c > v_max) v_max = v_abc.c;

	v_offset = -0.5f * (v_min + v_max);

	// Normalise: 
	// [-V_dc/2, V_dc/2] / V_dc -> [-0.5, 0.5]
	// 
	d_a = 0.5f + ((v_abc.a + v_offset) / cfg->v_dc);
	d_b = 0.5f + ((v_abc.b + v_offset) / cfg->v_dc);
	d_c = 0.5f + ((v_abc.c + v_offset) / cfg->v_dc);

	// guard against out-of-range duties, i.e. T_1 + T_2 > T_s
	d_min = d_a;
	if (d_b < d_min) d_min = d_b;
	if (d_c < d_min) d_min = d_c;

	d_max = d_a;
	if (d_b > d_max) d_max = d_b;
	if (d_c > d_max) d_max = d_c;

	out->was_clipped = false;
	if ((d_min < 0.0f) || (d_max > 1.0f))
	{
		out->was_clipped = true;
		span = d_max - d_min;

		if (span <= 0.0f) return NFOC_ERR_OUT_OF_RANGE;
		
		if (span > 1.0f)
		{
			// compress the spread of d_a, d_b, d_c around their mean
			const nfoc_real_t scale = 1.0f / span;
			const nfoc_real_t mid = (d_a + d_b + d_c) / 3.0f;
			
			nfoc_real_t scaled_min, scaled_max;
			nfoc_real_t shift = 0.0f;
			
			d_a = mid + (scale * (d_a - mid));
			d_b = mid + (scale * (d_b - mid));			
			d_c = mid + (scale * (d_c - mid));

			scaled_min = d_a;
			if (d_b < scaled_min) scaled_min = d_b;
			if (d_c < scaled_min) scaled_min = d_c;

			scaled_max = d_a;
			if (d_b > scaled_max) scaled_max = d_b;
			if (d_c > scaled_max) scaled_max = d_c;

			if (scaled_min < 0.0f)
			{
				shift = -scaled_min;
			} 
			else if (scaled_max > 1.0f)
			{
				shift = 1.0f - scaled_max;
			}

			d_a += shift;
			d_b += shift;
			d_c += shift;
		} 
		else if (d_min < 0.0f)
		{
			const nfoc_real_t shift = -d_min;
			d_a += shift;
			d_b += shift;
			d_c += shift;
		}
		else
		{
			const nfoc_real_t shift = 1.0f - d_max;
			d_a += shift;
			d_b += shift;
			d_c += shift;
		}
	}

	out->duty_a = nfoc_clamp01(d_a);
	out->duty_b = nfoc_clamp01(d_b);
	out->duty_c = nfoc_clamp01(d_c);
	out->sector = sector;

	return NFOC_OK;
}


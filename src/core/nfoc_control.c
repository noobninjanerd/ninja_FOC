#include "nfoc/nfoc_control.h"

#include <math.h>
#include <stddef.h>

static bool nfoc_is_finite_real(nfoc_real_t x)
{
	return isfinite(x) != 0;
}

static nfoc_real_t nfoc_clamp_real(nfoc_real_t x, nfoc_real_t lo, nfoc_real_t hi)
{
	if (x < lo) return lo;
	if (x > hi) return hi;

	return x;
}

nfoc_status_t nfoc_PI_reset(nfoc_PI_state_t *state)
{
	if (state == NULL) return NFOC_ERR_NULL_PTR;

	state->integrator_mem = 0.0f;
	return NFOC_OK;
}

nfoc_status_t nfoc_PI_step(const nfoc_PI_config_t *cfg, nfoc_PI_state_t *state, nfoc_real_t error, nfoc_real_t *out)	
{
	nfoc_real_t p_term;
	nfoc_real_t i_candidate;
	nfoc_real_t raw_out;
	nfoc_real_t clamped_out;
	bool sat_high, sat_low;

	if ((cfg == NULL) || (state == NULL) || (out == NULL)) return NFOC_ERR_NULL_PTR;

	if (!nfoc_is_finite_real(error) ||
		!nfoc_is_finite_real(cfg->K_p) ||
		!nfoc_is_finite_real(cfg->K_i) ||
        	!nfoc_is_finite_real(cfg->dt_s) ||
        	!nfoc_is_finite_real(cfg->out_min) ||
        	!nfoc_is_finite_real(cfg->out_max) ||
        	!nfoc_is_finite_real(cfg->integ_min) ||
        	!nfoc_is_finite_real(cfg->integ_max) ||
        	!nfoc_is_finite_real(state->integrator_mem)) return NFOC_ERR_NAN_OR_INF;

	if ((cfg->dt_s <= 0.0f) ||
		(cfg->out_min > cfg->out_max) ||
		(cfg->integ_min > cfg->integ_max)) return NFOC_ERR_OUT_OF_RANGE;

	// Proportional & candidate integral update
	p_term = cfg->K_p * error;
	i_candidate = nfoc_clamp_real(state->integrator_mem + (cfg->K_i * cfg->dt_s * error), cfg->integ_min, cfg->integ_max);

	// compute out and clamp to actuator/rail limits
	raw_out = p_term + i_candidate;
	clamped_out = nfoc_clamp_real(raw_out, cfg->out_min, cfg->out_max);
	
	*out = clamped_out;

	// Saturated High:
	// if controller demands more positive output than out_max, and error is still pushing it upwards
	// or Saturated Low:
	// If the controller wants more negative output than out_min and error is still pushing it further negative
	sat_high = (raw_out > cfg->out_max) && (error > 0.0f);
	sat_low = (raw_out < cfg->out_min) && (error < 0.0f);
	
	// Decide whether to freeze integrator based on saturation + error sign
	if (!sat_high && !sat_low) state->integrator_mem = i_candidate;

	return NFOC_OK;
}


#ifndef NFOC_SATURATION_H
#define NFOC_SATURATION_H

#include "nfoc/nfoc_types.h"

typedef struct {
	// Linear SVPWM voltage-circle radius (e.g. V_dc / sqrt(3))
	nfoc_real_t v_max;
} nfoc_vcircle_config_t;

nfoc_status_t nfoc_limit_voltage_circle (const nfoc_vcircle_config_t *cfg, nfoc_dq_t in_dq, nfoc_dq_t *out_dq, bool *was_limited);

#endif /* NFOC_SATURATION_H */

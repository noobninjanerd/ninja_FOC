#ifndef NFOC_SVPWM_H
#define NFOC_SVPWM_H

#include <stdint.h>
#include "nfoc/nfoc_types.h"

typedef struct {
	nfoc_real_t v_dc;	// DC Bus Voltage (V)
} nfoc_SVPWM_config_t;

typedef struct {
	// duty normalised [0.0, 1.0]
	nfoc_real_t duty_a;
	nfoc_real_t duty_b;
	nfoc_real_t duty_c;
	uint8_t sector;		// Active Hexagon Sector: 1-6
	bool was_clipped; 	// true if T_1 + T_2 exceed T_s
} nfoc_SVPWM_out_t;

nfoc_status_t nfoc_SVPWM_compute(const nfoc_SVPWM_config_t *cfg, nfoc_al_be_t v_al_be, nfoc_SVPWM_out_t *out);

#endif /* NFOC_SVPWM_H */

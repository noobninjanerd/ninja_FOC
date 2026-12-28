#ifndef NFOC_CONTROL_H
#define NFOC_CONTROL_H

#include "nfoc/nfoc_types.h"

typedef struct {
	nfoc_real_t K_p;
	nfoc_real_t K_i;
	
	nfoc_real_t dt_s;	// control-loop period in seconds (50e-6f for 20 kHz)
	
	nfoc_real_t out_min;
	nfoc_real_t out_max;
	nfoc_real_t integ_min;	// integrator clamp limits
	nfoc_real_t integ_max;
} nfoc_PI_config_t;

// iso-26262-style partitioning suggests keeping read-only config
// separate from volatile runtime states
// this makes it obvious which struct gets zeroed(RAM) on reset()
typedef struct {
	nfoc_real_t integrator_mem;
} nfoc_PI_state_t;

nfoc_status_t nfoc_PI_reset(nfoc_PI_state_t *state);
nfoc_status_t nfoc_PI_step(const nfoc_PI_config_t *cfg, nfoc_PI_state_t *state, nfoc_real_t error, nfoc_real_t *out);

#endif /* NFOC_CONTROL_H */

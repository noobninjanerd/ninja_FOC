#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "nfoc/nfoc_control.h"

static int approx_eq(float a, float b, float tol)
{
	return fabsf(a - b) <= tol;
}

static void test_PI_null_and_nonfinite_guards(void)
{
	const nfoc_PI_config_t cfg = {
		.K_p = 1.0f,
		.K_i = 10.0f,
		.dt_s = 50e-6f,
		.out_min = -48.0f,
		.out_max = 48.0f,
		.integ_min = -48.0f,
		.integ_max = 48.0f,
	};

	nfoc_PI_state_t state = { .integrator_mem = 0.0f };
	float out = 0.0f;

	assert(nfoc_PI_reset(NULL) == NFOC_ERR_NULL_PTR);
	assert(nfoc_PI_step(NULL, &state, 1.0f, &out) == NFOC_ERR_NULL_PTR);
	assert(nfoc_PI_step(&cfg, NULL, 1.0f, &out) == NFOC_ERR_NULL_PTR);
	assert(nfoc_PI_step(&cfg, &state, 1.0f, NULL) == NFOC_ERR_NULL_PTR);

	assert(nfoc_PI_step(&cfg, &state, NAN, &out) == NFOC_ERR_NAN_OR_INF);
	assert(nfoc_PI_step(&cfg, &state, INFINITY, &out) == NFOC_ERR_NAN_OR_INF);

	state.integrator_mem = NAN;
	assert(nfoc_PI_step(&cfg, &state, 1.0f, &out) == NFOC_ERR_NAN_OR_INF);
}

static void test_PI_anti_windup_and_reset(void)
{
	const nfoc_PI_config_t cfg = {
		.K_p = 2.0f,
		.K_i = 1000.0f,
		.dt_s = 0.01f, 		// K_i * dt_s = 10.0 per step for hand checks
		.out_min = -48.0f,
		.out_max = 48.0f,
		.integ_min = -48.0f,
		.integ_max = 48.0f,
	};

	nfoc_PI_state_t state;
	float out = 0.0f;

	// Reset should clear memory
	assert(nfoc_PI_reset(&state) == NFOC_OK);
	assert(approx_eq(state.integrator_mem, 0.0f, 1e-6f));

	// drive hard positive to saturate output and freeze integrator
	for (int i = 0; i < 20; i++)
	{
		assert(nfoc_PI_step(&cfg, &state, 50.0f, &out) == NFOC_OK);
		assert(approx_eq(out, 48.0f, 1e-6f));
	}

	assert(state.integrator_mem <= 48.0f);

	// Reset should clear memory
	assert(nfoc_PI_reset(&state) == NFOC_OK);
	assert(approx_eq(state.integrator_mem, 0.0f, 1e-6f));
}

int main(void)
{
	test_PI_null_and_nonfinite_guards();
	test_PI_anti_windup_and_reset();
	printf("test_control: PASS\n");
	return 0;
}

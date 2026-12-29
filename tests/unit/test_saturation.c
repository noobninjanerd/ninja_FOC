#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "nfoc/nfoc_saturation.h"

static int approx_eq(float a, float b, float tol)
{
	return fabsf(a - b) <= tol;
}

static void test_vcircle_guards(void)
{
	const nfoc_vcircle_config_t cfg = { .v_max = 55.0f };
	const nfoc_vcircle_config_t bad_cfg = { .v_max = -1.0f };
	nfoc_dq_t in = { .d = 10.0f, .q = 10.0f };
	nfoc_dq_t out = { 0 };
	bool limited = false;

	assert(nfoc_limit_voltage_circle(NULL, in, &out, &limited) == NFOC_ERR_NULL_PTR);
	assert(nfoc_limit_voltage_circle(&cfg, in, NULL, &limited) == NFOC_ERR_NULL_PTR);

	in.d = NAN;
	assert(nfoc_limit_voltage_circle(&cfg, in, &out, &limited) == NFOC_ERR_NAN_OR_INF);

	in.d = 10.0f;
	assert(nfoc_limit_voltage_circle(&bad_cfg, in, &out, &limited) == NFOC_ERR_OUT_OF_RANGE);
}

static void test_vcircle_scaling_and_tiny_inputs(void)
{
	const nfoc_vcircle_config_t cfg = { .v_max = 50.0f };
	nfoc_dq_t in = { .d = 60.0f, .q = 80.0f }; // norm = 100 > 50 -> scale factor = 0.5
	nfoc_dq_t out = { 0 };
	bool limited = false;

	assert(nfoc_limit_voltage_circle(&cfg, in, &out, &limited) == NFOC_OK);
	assert(limited == true);
	assert(approx_eq(out.d, 30.0f, 1e-5f));
	assert(approx_eq(out.q, 40.0f, 1e-5f));

	// tiny finite input voltages : should be unchanged
	in.d = 1e-25f;
	in.q = -1e-25f;
	assert(nfoc_limit_voltage_circle(&cfg, in, &out, NULL) == NFOC_OK);
	assert(approx_eq(out.d, 1e-25f, 1e-30f));
	assert(approx_eq(out.q, -1e-25f, 1e-30f));
}

int main(void)
{
	test_vcircle_guards();
	test_vcircle_scaling_and_tiny_inputs();
	printf("test_saturation: PASS\n");
	return 0;
}

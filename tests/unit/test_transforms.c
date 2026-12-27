#include "nfoc/nfoc_transforms.h"

#include <assert.h> // debugging macro
#include <math.h>
#include <stdio.h>

#define TEST_PI     (3.14159265358979323846f)
#define TEST_TWO_PI (6.28318530717958647692f)

static int approx_eq(float a, float b, float tol)
{
    return fabsf(a - b) <= tol;
}

static void test_wrap_angle_guards(void)
{
    float wrapped = 0.0f;
    const float nan_val = NAN;
    const float inf_val = INFINITY;

    assert(nfoc_wrap_angle_pi(0.0f, NULL) == NFOC_ERR_NULL_PTR);
    assert(nfoc_wrap_angle_pi(nan_val, &wrapped) == NFOC_ERR_NAN_OR_INF);
    assert(nfoc_wrap_angle_pi(inf_val, &wrapped) == NFOC_ERR_NAN_OR_INF);
    assert(nfoc_wrap_angle_pi(-inf_val, &wrapped) == NFOC_ERR_NAN_OR_INF);
}

static void test_wrap_angle_periodicity_and_signs(void)
{
    float wrapped = 0.0f;

    // inside [-pi, pi)
    assert(nfoc_wrap_angle_pi(0.0f, &wrapped) == NFOC_OK);
    assert(approx_eq(wrapped, 0.0f, 1e-6f));

    assert(nfoc_wrap_angle_pi(0.7f, &wrapped) == NFOC_OK);
    assert(approx_eq(wrapped, 0.7f, 1e-6f));

    // multiples of 2*pi
    assert(nfoc_wrap_angle_pi(TEST_TWO_PI + 0.4f, &wrapped) == NFOC_OK);
    assert(approx_eq(wrapped, 0.4f, 1e-5f));

    assert(nfoc_wrap_angle_pi(-3.0f * TEST_TWO_PI - 0.8f, &wrapped) == NFOC_OK);
    assert(approx_eq(wrapped, -0.8f, 1e-5f));

    // large accumulated angle (simulating a long-running integrator)
    assert(nfoc_wrap_angle_pi(100.0f * TEST_TWO_PI + 1.0f, &wrapped) == NFOC_OK);
    assert(approx_eq(wrapped, 1.0f, 1e-3f));
}

static void test_trig_from_angle_matches_math_and_identity(void)
{
    nfoc_trig_t trig = { 0 };
    const float angles[] = { -10.0f, -TEST_PI, -1.2f, 0.0f, 1.5707963f, TEST_PI, 25.0f };
    const size_t n = sizeof(angles) / sizeof(angles[0]);

    assert(nfoc_trig_from_angle(0.5f, NULL) == NFOC_ERR_NULL_PTR);
    assert(nfoc_trig_from_angle(NAN, &trig) == NFOC_ERR_NAN_OR_INF);

    for (size_t i = 0; i < n; i++)
    {
        const float a = angles[i];

        assert(nfoc_trig_from_angle(a, &trig) == NFOC_OK);
        assert(approx_eq(trig.sin_theta, sinf(a), 1e-4f));
        assert(approx_eq(trig.cos_theta, cosf(a), 1e-4));
        
        const float norm_sq = (trig.sin_theta * trig.sin_theta) + (trig.cos_theta * trig.cos_theta);
        assert(approx_eq(norm_sq, 1.0f, 1e-4f));
    }
}

static void test_clarke_roundtrip_and_null_check(void)
{
    nfoc_abc_t in = { .a = 12.0f, .b = -6.0f, .c = -6.0f };
    nfoc_al_be_t al_be = { 0 };
    nfoc_abc_t abc_back = { 0 };

    assert(nfoc_clarke_fwd(NULL, &al_be) == NFOC_ERR_NULL_PTR);
    assert(nfoc_clarke_fwd(&in, &al_be) == NFOC_OK);
    assert(approx_eq(al_be.alpha, 12.0f, 1e-5f));
    assert(approx_eq(al_be.beta, 0.0f, 1e-5f));

    assert(nfoc_clarke_inv(&al_be, &abc_back) == NFOC_OK);
    assert(approx_eq(abc_back.a, in.a, 1e-5f));
    assert(approx_eq(abc_back.b, in.b, 1e-5f));
    assert(approx_eq(abc_back.c, in.c, 1e-5f));
}

static void test_park_orthogonality_roundtrip(void)
{
    const float theta = 0.7f;   // radians
    nfoc_trig_t trig = { .sin_theta = sinf(theta), .cos_theta = cosf(theta) };
    nfoc_al_be_t in = { .alpha = 4.5f, .beta = -8.2f };
    nfoc_dq_t dq = { 0 };
    nfoc_al_be_t out = { 0 };

    assert(nfoc_park_fwd(&in, &trig, &dq) == NFOC_OK);
    assert(nfoc_park_inv(&dq, &trig, &out) == NFOC_OK);

    assert(approx_eq(out.alpha, in.alpha, 1e-4f));
    assert(approx_eq(out.beta, in.beta, 1e-4f));
}

int main(void)
{
    test_clarke_roundtrip_and_null_check();
    test_park_orthogonality_roundtrip();
    test_wrap_angle_periodicity_and_signs();
    test_wrap_angle_guards();
    test_trig_from_angle_matches_math_and_identity();
    printf("test_transforms: PASS\n");
    return 0;
}

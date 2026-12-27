#include "nfoc/nfoc_transforms.h"

#include <assert.h> // debugging macro
#include <math.h>
#include <stdio.h>

static int approx_eq(float a, float b, float tol)
{
    return fabsf(a - b) <= tol;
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
    printf("test_transforms: PASS\n");
    return 0;
}

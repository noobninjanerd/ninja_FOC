#ifndef NFOC_TYPES_H
#define NFOC_TYPES_H

#include <stdbool.h>
#include <stdint.h>

typedef float nfoc_real_t;

typedef enum {
	NFOC_OK = 0,
	NFOC_ERR_NULL_PTR,
	NFOC_ERR_NAN_OR_INF,
	NFOC_ERR_OUT_OF_RANGE
} nfoc_status_t;

typedef struct {
	nfoc_real_t a;
	nfoc_real_t b;
	nfoc_real_t c;
} nfoc_abc_t;

typedef struct {
	nfoc_real_t alpha;
	nfoc_real_t beta;
} nfoc_al_be_t;

typedef struct {
	nfoc_real_t d;
	nfoc_real_t q;
} nfoc_dq_t;

#endif /* NFOC_TYPES_H */



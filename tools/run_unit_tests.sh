#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build/tests"

mkdir -p "${BUILD_DIR}"

compile_and_run() {
	local name="$1"
	shift
	local out_bin="${BUILD_DIR}/${name}"

	gcc -Wall -Wextra -Werror -std=c11 \
		-I"${ROOT_DIR}/include" \
		"$@" \
		-lm \
		-o "${out_bin}"

	"${out_bin}"
}

compile_and_run "test_transforms" \
	"${ROOT_DIR}/src/core/nfoc_transforms.c" \
	"${ROOT_DIR}/tests/unit/test_transforms.c"

compile_and_run "test_control" \
	"${ROOT_DIR}/src/core/nfoc_control.c"\
	"${ROOT_DIR}/tests/unit/test_control.c"

compile_and_run "test_saturation"\
	"${ROOT_DIR}/src/core/nfoc_saturation.c" \
	"${ROOT_DIR}/tests/unit/test_saturation.c"

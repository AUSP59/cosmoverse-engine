// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif

// Returns project version as a null-terminated string.
const char* cosmoverse_version_c(void);

// Computes 64-bit FNV-1a hash of a byte buffer.
unsigned long long cosmoverse_fnv1a64_c(const char* data, size_t len);

#ifdef __cplusplus
} // extern "C"
#endif

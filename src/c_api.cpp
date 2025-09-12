// SPDX-License-Identifier: Apache-2.0
#include "cosmoverse/c_api.h"
#include "cosmoverse/hash.hpp"
#include <string_view>

#ifndef COSMO_VERSION
#define COSMO_VERSION "0.0.0"
#endif

extern "C" {

const char* cosmoverse_version_c(void) {
  return COSMO_VERSION;
}

unsigned long long cosmoverse_fnv1a64_c(const char* data, size_t len) {
  if (!data) return 0ULL;
  return (unsigned long long)cosmoverse::fnv1a64(std::string_view(data, len));
}

} // extern "C"

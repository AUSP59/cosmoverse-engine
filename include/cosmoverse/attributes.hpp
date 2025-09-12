// SPDX-License-Identifier: Apache-2.0
#pragma once

#if defined(_MSC_VER)
  #if defined(COSMOVERSE_BUILD_SHARED)
    #define COSMO_API __declspec(dllexport)
  #elif defined(COSMOVERSE_USE_SHARED)
    #define COSMO_API __declspec(dllimport)
  #else
    #define COSMO_API
  #endif
  #define COSMO_DEPRECATED(msg) __declspec(deprecated(msg))
#else
  #if defined(COSMOVERSE_BUILD_SHARED)
    #define COSMO_API __attribute__((visibility("default")))
  #else
    #define COSMO_API
  #endif
  #define COSMO_DEPRECATED(msg) __attribute__((deprecated(msg)))
#endif

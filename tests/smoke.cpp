// SPDX-License-Identifier: Apache-2.0
#include <cassert>
#include <string>
#include "cosmoverse/cosmoverse.hpp"
#include "cosmoverse/log.hpp"
int main() {
  auto v = cosmoverse::version();
  assert(!v.empty());
  cosmoverse::log_info("smoke ok");
  return 0;
}

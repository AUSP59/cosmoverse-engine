#include <cstdlib>

// SPDX-License-Identifier: Apache-2.0
#include "cosmoverse/config_env.hpp"
#include <cassert>
#include <fstream>
int main(){
  const char* path = "tmp_env.ini";
  std::ofstream o(path); o << "[s]\nk=v\n";
  #if defined(_WIN32)
  _putenv_s("COSMO_CONFIG", path);
#else
  setenv("COSMO_CONFIG", path, 1);
#endif
  cosmoverse::Config cfg; bool ok = cosmoverse::load_default_config(cfg);
  assert(ok); auto v = cfg.get("s.k"); assert(v && *v=="v");
  #if defined(_WIN32)
  _putenv_s("COSMO_CONFIG", "");
#else
  unsetenv("COSMO_CONFIG");
#endif
  std::remove(path);
  return 0;
}

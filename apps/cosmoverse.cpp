// SPDX-License-Identifier: Apache-2.0
#include <iostream>
#include <string>
#include "cosmoverse/cosmoverse.hpp"
#include "cosmoverse/hash.hpp"
#include "cosmoverse/log.hpp"

static void print_help(){
  std::cout << "Cosmoverse Engine CLI " << std::string(cosmoverse::version()) << "\n"
            << "Usage: cosmoverse <command> [args]\n\n"
            << "Commands:\n"
            << "  help                 Show this message\n"
            << "  version              Print version\n"
            << "  hash <string>        Print FNV-1a 64-bit hash of string\n";
}

int main(int argc, char** argv){
  if (argc <= 1 || std::string(argv[1]) == "help" || std::string(argv[1]) == "--help"){
    print_help(); return 0;
  }
  std::string cmd = argv[1];
  if (cmd == "version"){
    std::cout << cosmoverse::version() << "\n"; return 0;
  } else if (cmd == "hash"){
    if (argc < 3){ std::cerr << "error: missing <string>\n"; return 2; }
    auto h = cosmoverse::fnv1a64(argv[2]);
    std::cout << h << "\n"; return 0;
  } else {
    std::cerr << "unknown command: " << cmd << "\n";
    print_help();
    return 2;
  }
}

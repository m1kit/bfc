// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include <iostream>

#include "compiler.hpp"

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) {
    std::cerr << "Usage: " << argv[0] << " <input.bf> [<output.ll>]"
              << std::endl;
    return 1;
  }

  Compiler compiler;
  const char* dest = (argc == 3) ? argv[2] : "a.ll";
  compiler.compile(argv[1], dest);

  return 0;
}

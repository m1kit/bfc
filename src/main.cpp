// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include <iostream>

#include "compiler.hpp"

namespace {

// Prints usage information and exits with the specified code.
void PrintUsageAndExit(const char* program_name, int exit_code) {
  std::cerr << "Usage: " << program_name << " <input.bf> [<output.ll>]"
            << std::endl;
  std::cerr << "  input.bf   - Brainfuck source file to compile" << std::endl;
  std::cerr << "  output.ll  - Output LLVM IR file (default: a.ll)"
            << std::endl;
  std::exit(exit_code);
}

}  // namespace

int main(int argc, char** argv) {
  // Validate command line arguments.
  if (argc < 2 || argc > 3) {
    PrintUsageAndExit(argv[0], 1);
  }

  // Determine output filename.
  const char* input_file = argv[1];
  const char* output_file = (argc == 3) ? argv[2] : "a.ll";

  // Compile the Brainfuck source file.
  Compiler compiler;
  compiler.compile(input_file, output_file);

  return 0;
}

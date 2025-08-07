# Brainfuck Compiler

This project is a Brainfuck compiler that translates Brainfuck code into LLVM IR and then compiles it into an executable.

## Project Structure

*   `src/`: Contains the source code for the compiler.
*   `include/`: Contains header files.
*   `build/`: Directory for build artifacts.
*   `testcases/`: Contains various Brainfuck test programs and their expected outputs.

## Building the Project

To build the compiler, simply run `make` in the root directory:

```bash
make
```

This will create the `brainfuck_compiler` executable in the `build/` directory.

## Running Tests

To run the test suite, use the `make test` command:

```bash
make test
```

This will execute the `run_tests.sh` script, which compiles and runs the test cases located in the `testcases/` directory.

## Cleaning the Project

To remove build artifacts and test outputs, run `make clean`:

```bash
make clean
```

## Code Formatting

To format the C++ source code using `clang-format`, use `make format`:

```bash
make format
```

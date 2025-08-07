# Gemini Build Instructions

This document provides instructions on how to build the `brainfuck_compiler` project using CMake.

## Prerequisites

*   CMake 3.10 or higher
*   A C++17 compliant compiler (e.g., Clang, GCC)
*   LLVM and its development libraries

## Building the Project

1.  Create a build directory:

    ```bash
    mkdir build
    ```

2.  Navigate into the build directory:

    ```bash
    cd build
    ```

3.  Run CMake to configure the project:

    ```bash
    cmake ..
    ```

4.  Build the project using Make:

    ```bash
    make
    ```

This will create the `brainfuck_compiler` executable in the `build` directory.

## Running Tests

To run the test suite, first build the project, then run the `run_tests.sh` script from the root directory:

```bash
./run_tests.sh
```

## Code Formatting

To format the C++ source code using `clang-format`, use the `format` target with Make from within the build directory:

```bash
make format
```

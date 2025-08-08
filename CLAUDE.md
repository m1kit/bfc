# Claude Code Project Guide

This document provides comprehensive instructions for building and working with the `brainfuck_compiler` project using Claude Code.

## Prerequisites

- CMake 3.10 or higher
- C++17 compliant compiler (Clang, GCC)
- LLVM and its development libraries

## Quick Start

### Build Commands
```bash
mkdir build && cd build
cmake ..
make
```

### Test Commands
```bash
./run_tests.sh
```

### Code Formatting
```bash
cd build && make format
```

## Project Structure

- `src/` - Main compiler source code
- `include/` - Header files
- `rtlib/` - Custom runtime library
- `tests/` - Test files and scripts
- `build/` - Build artifacts (created during build)

## Development Workflow

### Building
1. Create build directory: `mkdir build`
2. Configure with CMake: `cd build && cmake ..`
3. Compile: `make`
4. Executable location: `build/brainfuck_compiler`

### Testing
- Run all tests: `./run_tests.sh` (from project root)
- Tests validate compiler functionality and output correctness

### Code Quality
- Format code: `make format` (from build directory)
- Uses `clang-format` for consistent C++ style
- Run before committing changes

### Git Workflow
- Current branch tracking: `master`
- Always run tests before committing
- Format code before creating pull requests

## Claude Code Best Practices

### When Working with Claude Code
1. **Always build** after making changes: `cd build && make`
2. **Always format code** after changes: `cd build && make format`
3. **Always run tests** after making changes: `./run_tests.sh`
4. **Check git status** regularly to track modifications

**CRITICAL**: Always run formatting (`make format`) after any code changes - this is mandatory for code consistency.

### Common Commands for Claude
- Build: `cd build && make`
- Format: `cd build && make format` (ALWAYS run after code changes)
- Test: `./run_tests.sh`
- Clean build: `rm -rf build && mkdir build && cd build && cmake .. && make`

### Standard Workflow
1. Make code changes
2. `cd build && make` (build)
3. `cd build && make format` (format - MANDATORY)
4. `./run_tests.sh` (test)
5. Commit changes

## Troubleshooting

### Build Issues
- Ensure LLVM development libraries are installed
- Check CMake version: `cmake --version`
- Verify compiler supports C++17

### Test Failures
- Rebuild before testing: `cd build && make`
- Check test output for specific failure details
- Ensure runtime library (`rtlib/lib.c`) is properly linked

## Recent Changes
- Custom runtime library implementation
- Inlined instruction functions
- Fork ('Y') instruction support
- CMake migration from Makefile
- Member function refactoring for Brainfuck instructions
#!/bin/bash

set -e

COMPILER=./build/brainfuck_compiler
CLANG=clang++
CC=clang

# Compile the C runtime library
$CC -c rtlib/lib.c -o build/lib.o

for test_dir in testcases/*; do
    if [ -d "$test_dir" ]; then
        test_name=$(basename "$test_dir")
        echo "Running test: $test_name"

        bf_file="$test_dir/test.bf"
        expected_file="$test_dir/expected.out"
        input_file="$test_dir/input.in"
        executable="$test_dir/test_executable"
        actual_file="$test_dir/actual.out"

        # Compile brainfuck to LLVM IR
        ll_file="$test_dir/test.ll"
        $COMPILER "$bf_file" "$ll_file"

        # Compile LLVM IR to executable
        $CLANG "$ll_file" build/lib.o -o "$executable"

        # Run executable
        if [ -f "$input_file" ]; then
            ./"$executable" < "$input_file" > "$actual_file"
        else
            ./"$executable" > "$actual_file"
        fi

        # Compare output
        if diff -q "$actual_file" "$expected_file"; then
            echo "Test $test_name PASSED"
        else
            echo "Test $test_name FAILED"
            echo "Expected:"
            cat "$expected_file"
            echo "Actual:"
            cat "$actual_file"
            exit 1
        fi

        echo ""
    fi
done

echo "All tests passed!"
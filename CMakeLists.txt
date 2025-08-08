cmake_minimum_required(VERSION 3.10)
project(brainfuck_compiler)

# Use llvm-config to get compiler and linker flags
execute_process(
    COMMAND llvm-config --cxxflags
    OUTPUT_VARIABLE LLVM_CXX_FLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
execute_process(
    COMMAND llvm-config --ldflags --system-libs --libs all
    OUTPUT_VARIABLE LLVM_LDFLAGS
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

include_directories(include)

add_executable(brainfuck_compiler src/main.cpp src/compiler.cpp rtlib/lib.c)
set_target_properties(brainfuck_compiler PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

# Add LLVM flags to the target
separate_arguments(LLVM_CXX_FLAGS_LIST NATIVE_COMMAND ${LLVM_CXX_FLAGS})
target_compile_options(brainfuck_compiler PRIVATE ${LLVM_CXX_FLAGS_LIST})
# The LDFLAGS are passed to the linker, so they should be in target_link_libraries
separate_arguments(LLVM_LDFLAGS_LIST NATIVE_COMMAND ${LLVM_LDFLAGS})
target_link_libraries(brainfuck_compiler PRIVATE ${LLVM_LDFLAGS_LIST})

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(brainfuck_compiler PRIVATE -Wall -Wextra -Wno-unused-parameter -fsanitize=address)
    target_link_libraries(brainfuck_compiler PRIVATE -fsanitize=address)
endif()

# Add a "format" target to run clang-format
find_program(CLANG_FORMAT NAMES clang-format)
if(CLANG_FORMAT)
    file(GLOB_RECURSE SOURCES "src/*.cpp" "include/*.hpp")
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${SOURCES}
        COMMENT "Formatting source code with clang-format"
    )
endif()
// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#ifndef COMPILER_HPP_
#define COMPILER_HPP_

#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>

#include <memory>
#include <stack>
#include <vector>

// The Compiler class encapsulates the logic for compiling Brainfuck source code
// into LLVM Intermediate Representation (IR).
class Compiler {
 public:
  // Constructs a new Compiler instance, initializing LLVM components.
  Compiler();

  // Destroys the Compiler instance.
  ~Compiler();

  // Compiles the Brainfuck source file at the given path and writes the
  // resulting LLVM IR to the destination path.
  //
  // @param source The path to the Brainfuck source file.
  // @param dest The path to write the LLVM IR to.
  void compile(const char* source, const char* dest);

 private:
  // Function creation methods for Brainfuck instruction implementations.
  void create_bf_body_func();
  void create_ptr_inc_func();
  void create_ptr_dec_func();
  void create_val_inc_func();
  void create_val_dec_func();
  void create_output_func();
  void create_input_func();
  void create_child_trampoline_func();

  // LLVM context that owns and manages the core LLVM data structures.
  std::unique_ptr<llvm::LLVMContext> context_;

  // LLVM module that contains all the functions and global variables.
  std::unique_ptr<llvm::Module> module_;

  // LLVM IR builder for creating instructions.
  std::unique_ptr<llvm::IRBuilder<>> builder_;

  // LLVM type for a pointer to an 8-bit integer.
  llvm::PointerType* int8_ptr_type_;

  // Global variable representing the Brainfuck data pointer.
  llvm::GlobalVariable* data_ptr_global_;

  // External runtime function callees.
  llvm::FunctionCallee putchar_func_;
  llvm::FunctionCallee getchar_func_;
  llvm::FunctionCallee fork_func_;

  // Generated Brainfuck instruction functions.
  llvm::Function* bf_body_func_;
  llvm::Function* ptr_inc_func_;
  llvm::Function* ptr_dec_func_;
  llvm::Function* val_inc_func_;
  llvm::Function* val_dec_func_;
  llvm::Function* output_func_;
  llvm::Function* input_func_;
  llvm::Function* child_trampoline_func_;

  // Vector of basic blocks, one for each instruction in the source.
  std::vector<llvm::BasicBlock*> block_addrs_;
};

#endif  // COMPILER_HPP_

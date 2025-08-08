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

class Compiler {
 public:
  Compiler();
  ~Compiler();

  void compile(const char* source, const char* dest);

 private:
  void create_ptr_inc_func();
  void create_ptr_dec_func();
  void create_val_inc_func();
  void create_val_dec_func();
  void create_output_func();
  void create_input_func();
  void process_loop_start();
  void process_loop_end();
  void process_fork();

  std::unique_ptr<llvm::LLVMContext> context;
  std::unique_ptr<llvm::Module> module;
  std::unique_ptr<llvm::IRBuilder<>> builder;
  std::stack<std::pair<llvm::BasicBlock*, llvm::BasicBlock*>> loopStack;
  llvm::PointerType* int8PtrType;
  llvm::GlobalVariable* dataPtrGlobal;
  llvm::FunctionCallee putcharFunc;
  llvm::FunctionCallee getcharFunc;
  llvm::FunctionCallee forkFunc;
  llvm::Function* ptr_inc_func_;
  llvm::Function* ptr_dec_func_;
  llvm::Function* val_inc_func_;
  llvm::Function* val_dec_func_;
  llvm::Function* output_func_;
  llvm::Function* input_func_;
};

#endif  // COMPILER_HPP_

// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#ifndef COMPILER_HPP
#define COMPILER_HPP

#include <memory>
#include <stack>
#include <utility>

#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/Module.h"

class Compiler {
public:
    Compiler();
    ~Compiler();

    void compile(const char* source, const char* dest);
    void emitExecutable(const char* filename);

private:
    std::unique_ptr<llvm::LLVMContext> context;
    std::unique_ptr<llvm::Module> module;
    std::unique_ptr<llvm::IRBuilder<>> builder;
    std::stack<std::pair<llvm::BasicBlock*, llvm::BasicBlock*>> loopStack;
    llvm::GlobalVariable* dataPtrGlobal;
    llvm::PointerType* int8PtrType;
};

#endif // COMPILER_HPP

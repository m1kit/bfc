// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include "compiler.hpp"

#include <llvm/TargetParser/Host.h>  // Corrected include for Host.h

#include <fstream>
#include <iostream>
#include <stack>
#include <vector>

#include "llvm/IR/IRBuilder.h"
#include "llvm/IR/LLVMContext.h"
#include "llvm/IR/LegacyPassManager.h"
#include "llvm/IR/Module.h"
#include "llvm/IR/Verifier.h"
#include "llvm/Support/FileSystem.h"
#include "llvm/Support/TargetSelect.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Target/TargetMachine.h"
#include "llvm/Target/TargetOptions.h"

Compiler::Compiler() {
  llvm::InitializeAllTargetInfos();
  llvm::InitializeAllTargets();
  llvm::InitializeAllTargetMCs();
  llvm::InitializeAllAsmPrinters();
  llvm::InitializeAllAsmParsers();

  context = std::make_unique<llvm::LLVMContext>();
  module = std::make_unique<llvm::Module>("brainfuck", *context);
  module->setTargetTriple(
      llvm::sys::getDefaultTargetTriple());  // Set target triple here
  builder = std::make_unique<llvm::IRBuilder<>>(*context);

  // Initialize int8PtrType and dataPtrGlobal as members
  int8PtrType = llvm::PointerType::get(builder->getInt8Ty(), 0);
  dataPtrGlobal = nullptr;
  ptr_inc_func_ = nullptr;
  ptr_dec_func_ = nullptr;
  val_inc_func_ = nullptr;
  val_dec_func_ = nullptr;
  output_func_ = nullptr;
  input_func_ = nullptr;
  putcharFunc = llvm::FunctionCallee();
  getcharFunc = llvm::FunctionCallee();
  forkFunc = llvm::FunctionCallee();
}

Compiler::~Compiler() {
  // Destructor
}

void Compiler::create_ptr_inc_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  ptr_inc_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "ptr_inc", module.get());
  ptr_inc_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", ptr_inc_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* newPtr = builder->CreateGEP(builder->getInt8Ty(), ptr,
                                           builder->getInt32(1), "new_ptr");
  builder->CreateStore(newPtr, dataPtrGlobal);
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::create_ptr_dec_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  ptr_dec_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "ptr_dec", module.get());
  ptr_dec_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", ptr_dec_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* newPtr = builder->CreateGEP(builder->getInt8Ty(), ptr,
                                           builder->getInt32(-1), "new_ptr");
  builder->CreateStore(newPtr, dataPtrGlobal);
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::create_val_inc_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  val_inc_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "val_inc", module.get());
  val_inc_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", val_inc_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* val = builder->CreateLoad(builder->getInt8Ty(), ptr, "val");
  llvm::Value* newVal = builder->CreateAdd(val, builder->getInt8(1), "new_val");
  builder->CreateStore(newVal, ptr);
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::create_val_dec_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  val_dec_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "val_dec", module.get());
  val_dec_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", val_dec_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* val = builder->CreateLoad(builder->getInt8Ty(), ptr, "val");
  llvm::Value* newVal = builder->CreateSub(val, builder->getInt8(1), "new_val");
  builder->CreateStore(newVal, ptr);
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::create_output_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  output_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "output", module.get());
  output_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", output_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* val = builder->CreateLoad(builder->getInt8Ty(), ptr, "val");
  builder->CreateCall(putcharFunc,
                      {builder->CreateZExt(val, builder->getInt32Ty())});
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::create_input_func() {
  auto* current_block = builder->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder->getVoidTy(), false);
  input_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "input", module.get());
  input_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context, "entry", input_func_);
  builder->SetInsertPoint(entry);

  llvm::Value* val = builder->CreateCall(getcharFunc, {}, "val");
  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  builder->CreateStore(builder->CreateTrunc(val, builder->getInt8Ty()), ptr);
  builder->CreateRetVoid();

  builder->SetInsertPoint(current_block);
}

void Compiler::process_loop_start() {
  llvm::Function* mainFunc = builder->GetInsertBlock()->getParent();
  llvm::BasicBlock* loopCond =
      llvm::BasicBlock::Create(*context, "loop_cond", mainFunc);
  llvm::BasicBlock* loopBody =
      llvm::BasicBlock::Create(*context, "loop_body", mainFunc);
  llvm::BasicBlock* loopEnd =
      llvm::BasicBlock::Create(*context, "loop_end", mainFunc);

  builder->CreateBr(loopCond);
  builder->SetInsertPoint(loopCond);

  llvm::Value* ptr = builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr");
  llvm::Value* val = builder->CreateLoad(builder->getInt8Ty(), ptr, "val");
  llvm::Value* cond = builder->CreateICmpNE(val, builder->getInt8(0), "cond");
  builder->CreateCondBr(cond, loopBody, loopEnd);

  builder->SetInsertPoint(loopBody);
  loopStack.push({loopCond, loopEnd});
}

void Compiler::process_loop_end() {
  if (loopStack.empty()) {
    std::cerr << "Error: unmatched ]" << std::endl;
    return;
  }
  std::pair<llvm::BasicBlock*, llvm::BasicBlock*> loop = loopStack.top();
  loopStack.pop();
  builder->CreateBr(loop.first);
  builder->SetInsertPoint(loop.second);
}

void Compiler::process_fork() {
  llvm::Function* mainFunc = builder->GetInsertBlock()->getParent();

  llvm::BasicBlock* parentBlock =
      llvm::BasicBlock::Create(*context, "parent_block", mainFunc);
  llvm::BasicBlock* childBlock =
      llvm::BasicBlock::Create(*context, "child_block", mainFunc);
  llvm::BasicBlock* mergeBlock =
      llvm::BasicBlock::Create(*context, "merge_block", mainFunc);

  llvm::Value* pid = builder->CreateCall(forkFunc, {}, "pid");
  llvm::Value* isChild =
      builder->CreateICmpEQ(pid, builder->getInt32(0), "is_child");

  builder->CreateCondBr(isChild, childBlock, parentBlock);

  // Parent Block
  builder->SetInsertPoint(parentBlock);
  llvm::Value* ptrParent =
      builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr_parent");
  builder->CreateStore(builder->getInt8(0), ptrParent);
  builder->CreateBr(mergeBlock);

  // Child Block
  builder->SetInsertPoint(childBlock);
  llvm::Value* ptrChild =
      builder->CreateLoad(int8PtrType, dataPtrGlobal, "ptr_child");
  llvm::Value* newPtrChild = builder->CreateGEP(
      builder->getInt8Ty(), ptrChild, builder->getInt32(1), "new_ptr_child");
  builder->CreateStore(newPtrChild, dataPtrGlobal);
  builder->CreateStore(builder->getInt8(1), newPtrChild);
  builder->CreateBr(mergeBlock);

  // Merge Block
  builder->SetInsertPoint(mergeBlock);
}

void Compiler::compile(const char* source, const char* dest) {
  std::ifstream file(source);
  if (!file.is_open()) {
    std::cerr << "Error: could not open file " << source << std::endl;
    return;
  }

  std::vector<char> commands((std::istreambuf_iterator<char>(file)),
                             std::istreambuf_iterator<char>());
  file.close();

  // Create the main function
  llvm::FunctionType* mainFuncType =
      llvm::FunctionType::get(builder->getInt32Ty(), false);
  llvm::Function* mainFunc = llvm::Function::Create(
      mainFuncType, llvm::Function::ExternalLinkage, "main", module.get());
  llvm::BasicBlock* entry =
      llvm::BasicBlock::Create(*context, "entry", mainFunc);
  builder->SetInsertPoint(entry);

  // Create the global variable for data_ptr here
  dataPtrGlobal = new llvm::GlobalVariable(*module, int8PtrType, false,
                                           llvm::GlobalValue::ExternalLinkage,
                                           nullptr, "data_ptr");
  dataPtrGlobal->setInitializer(llvm::ConstantPointerNull::get(int8PtrType));

  // Allocate memory using calloc and store in global dataPtr
  llvm::FunctionType* callocType = llvm::FunctionType::get(
      int8PtrType, {builder->getInt32Ty(), builder->getInt32Ty()}, false);
  llvm::FunctionCallee callocFunc =
      module->getOrInsertFunction("calloc", callocType);
  llvm::Value* allocatedMemory = builder->CreateCall(
      callocFunc, {builder->getInt32(30000), builder->getInt32(1)},
      "allocated_memory");
  builder->CreateStore(allocatedMemory, dataPtrGlobal);

  // Create getchar and putchar functions
  llvm::FunctionType* putcharFuncType = llvm::FunctionType::get(
      builder->getInt32Ty(), {builder->getInt32Ty()}, false);
  putcharFunc = module->getOrInsertFunction("putchar", putcharFuncType);

  llvm::FunctionType* getcharFuncType =
      llvm::FunctionType::get(builder->getInt32Ty(), false);
  getcharFunc = module->getOrInsertFunction("getchar", getcharFuncType);

  llvm::FunctionType* forkFuncType =
      llvm::FunctionType::get(builder->getInt32Ty(), false);
  forkFunc = module->getOrInsertFunction("fork", forkFuncType);

  create_ptr_inc_func();
  create_ptr_dec_func();
  create_val_inc_func();
  create_val_dec_func();
  create_output_func();
  create_input_func();

  std::cout << "Compiling " << source << std::endl;
  for (char command : commands) {
    switch (command) {
      case '>':
        builder->CreateCall(ptr_inc_func_);
        break;
      case '<':
        builder->CreateCall(ptr_dec_func_);
        break;
      case '+':
        builder->CreateCall(val_inc_func_);
        break;
      case '-':
        builder->CreateCall(val_dec_func_);
        break;
      case '.':
        builder->CreateCall(output_func_);
        break;
      case ',':
        builder->CreateCall(input_func_);
        break;
      case '[':
        process_loop_start();
        break;
      case ']':
        process_loop_end();
        break;
      case 'Y':
        process_fork();
        break;
    }
  }

  builder->CreateRet(builder->getInt32(0));

  llvm::verifyFunction(*mainFunc);

  std::error_code EC;
  llvm::raw_fd_ostream dest_stream(dest, EC, llvm::sys::fs::OF_None);
  if (EC) {
    std::cerr << "Error opening file: " << EC.message() << std::endl;
    return;
  }
  module->print(dest_stream, nullptr);
}

// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include "compiler.hpp"

#include <llvm/TargetParser/Host.h>

#include <fstream>
#include <iostream>
#include <stack>
#include <string>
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
  // Initialize LLVM target information for code generation.
  llvm::InitializeAllTargetInfos();
  llvm::InitializeAllTargets();
  llvm::InitializeAllTargetMCs();
  llvm::InitializeAllAsmPrinters();
  llvm::InitializeAllAsmParsers();

  // Create core LLVM components.
  context_ = std::make_unique<llvm::LLVMContext>();
  module_ = std::make_unique<llvm::Module>("brainfuck", *context_);
  module_->setTargetTriple(llvm::sys::getDefaultTargetTriple());
  builder_ = std::make_unique<llvm::IRBuilder<>>(*context_);

  // Initialize type and variable pointers.
  int8_ptr_type_ = llvm::PointerType::get(builder_->getInt8Ty(), 0);
  data_ptr_global_ = nullptr;

  // Initialize function pointers to nullptr.
  bf_body_func_ = nullptr;
  ptr_inc_func_ = nullptr;
  ptr_dec_func_ = nullptr;
  val_inc_func_ = nullptr;
  val_dec_func_ = nullptr;
  output_func_ = nullptr;
  input_func_ = nullptr;
  child_trampoline_func_ = nullptr;
  putchar_func_ = llvm::FunctionCallee();
  getchar_func_ = llvm::FunctionCallee();
  fork_func_ = llvm::FunctionCallee();
}

Compiler::~Compiler() = default;

void Compiler::create_child_trampoline_func() {
  auto* current_block = builder_->GetInsertBlock();

  llvm::FunctionType* func_type =
      llvm::FunctionType::get(builder_->getVoidTy(), {int8_ptr_type_}, false);

  child_trampoline_func_ =
      llvm::Function::Create(func_type, llvm::Function::InternalLinkage,
                             "bf_child_trampoline", module_.get());
  child_trampoline_func_->arg_begin()->setName("resume_addr");

  llvm::BasicBlock* entry =
      llvm::BasicBlock::Create(*context_, "entry", child_trampoline_func_);
  builder_->SetInsertPoint(entry);

  // Child process logic: increment pointer and set value to 1.
  llvm::Value* ptr_child =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr_child");
  llvm::Value* new_ptr_child = builder_->CreateGEP(
      builder_->getInt8Ty(), ptr_child, builder_->getInt32(1), "new_ptr_child");
  builder_->CreateStore(new_ptr_child, data_ptr_global_);
  builder_->CreateStore(builder_->getInt8(1), new_ptr_child);

  // Continue execution from the resume address.
  builder_->CreateCall(bf_body_func_, {child_trampoline_func_->arg_begin()});
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_ptr_inc_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  ptr_inc_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "ptr_inc", module_.get());
  ptr_inc_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", ptr_inc_func_);
  builder_->SetInsertPoint(entry);

  // Implement '>': increment data pointer.
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  llvm::Value* new_ptr = builder_->CreateGEP(builder_->getInt8Ty(), ptr,
                                             builder_->getInt32(1), "new_ptr");
  builder_->CreateStore(new_ptr, data_ptr_global_);
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_ptr_dec_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  ptr_dec_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "ptr_dec", module_.get());
  ptr_dec_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", ptr_dec_func_);
  builder_->SetInsertPoint(entry);

  // Implement '<': decrement data pointer.
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  llvm::Value* new_ptr = builder_->CreateGEP(builder_->getInt8Ty(), ptr,
                                             builder_->getInt32(-1), "new_ptr");
  builder_->CreateStore(new_ptr, data_ptr_global_);
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_val_inc_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  val_inc_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "val_inc", module_.get());
  val_inc_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", val_inc_func_);
  builder_->SetInsertPoint(entry);

  // Implement '+': increment value at current pointer.
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  llvm::Value* val = builder_->CreateLoad(builder_->getInt8Ty(), ptr, "val");
  llvm::Value* new_val =
      builder_->CreateAdd(val, builder_->getInt8(1), "new_val");
  builder_->CreateStore(new_val, ptr);
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_val_dec_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  val_dec_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "val_dec", module_.get());
  val_dec_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", val_dec_func_);
  builder_->SetInsertPoint(entry);

  // Implement '-': decrement value at current pointer.
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  llvm::Value* val = builder_->CreateLoad(builder_->getInt8Ty(), ptr, "val");
  llvm::Value* new_val =
      builder_->CreateSub(val, builder_->getInt8(1), "new_val");
  builder_->CreateStore(new_val, ptr);
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_output_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  output_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "output", module_.get());
  output_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", output_func_);
  builder_->SetInsertPoint(entry);

  // Implement '.': output character at current pointer.
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  llvm::Value* val = builder_->CreateLoad(builder_->getInt8Ty(), ptr, "val");
  builder_->CreateCall(putchar_func_,
                       {builder_->CreateZExt(val, builder_->getInt32Ty())});
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_input_func() {
  auto* current_block = builder_->GetInsertBlock();
  auto* func_type = llvm::FunctionType::get(builder_->getVoidTy(), false);
  input_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "input", module_.get());
  input_func_->addFnAttr(llvm::Attribute::AlwaysInline);
  auto* entry = llvm::BasicBlock::Create(*context_, "entry", input_func_);
  builder_->SetInsertPoint(entry);

  // Implement ',': read character and store at current pointer.
  llvm::Value* val = builder_->CreateCall(getchar_func_, {}, "val");
  llvm::Value* ptr =
      builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
  builder_->CreateStore(builder_->CreateTrunc(val, builder_->getInt8Ty()), ptr);
  builder_->CreateRetVoid();

  if (current_block) {
    builder_->SetInsertPoint(current_block);
  }
}

void Compiler::create_bf_body_func() {
  llvm::FunctionType* func_type =
      llvm::FunctionType::get(builder_->getVoidTy(), {int8_ptr_type_}, false);
  bf_body_func_ = llvm::Function::Create(
      func_type, llvm::Function::InternalLinkage, "bf_body", module_.get());
  bf_body_func_->arg_begin()->setName("dest");
}

void Compiler::compile(const char* source, const char* dest) {
  // Read and validate the Brainfuck source file.
  std::ifstream file(source);
  if (!file.is_open()) {
    std::cerr << "Error: could not open file " << source << std::endl;
    return;
  }

  std::vector<char> commands((std::istreambuf_iterator<char>(file)),
                             std::istreambuf_iterator<char>());
  file.close();

  // Create jump mapping for loop brackets '[' and ']'.
  std::vector<size_t> jump_map(commands.size());
  std::stack<size_t> bracket_stack;
  for (size_t i = 0; i < commands.size(); ++i) {
    if (commands[i] == '[') {
      bracket_stack.push(i);
    } else if (commands[i] == ']') {
      if (bracket_stack.empty()) {
        std::cerr << "Error: unmatched ] at " << i << std::endl;
        return;
      }
      size_t start = bracket_stack.top();
      bracket_stack.pop();
      jump_map[start] = i;
      jump_map[i] = start;
    }
  }
  if (!bracket_stack.empty()) {
    std::cerr << "Error: unmatched [ at " << bracket_stack.top() << std::endl;
    return;
  }

  // Create the main function.
  llvm::FunctionType* main_func_type =
      llvm::FunctionType::get(builder_->getInt32Ty(), false);
  llvm::Function* main_func = llvm::Function::Create(
      main_func_type, llvm::Function::ExternalLinkage, "main", module_.get());
  llvm::BasicBlock* main_entry =
      llvm::BasicBlock::Create(*context_, "entry", main_func);
  builder_->SetInsertPoint(main_entry);

  // Create global variable for the Brainfuck data pointer.
  data_ptr_global_ = new llvm::GlobalVariable(
      *module_, int8_ptr_type_, false, llvm::GlobalValue::ExternalLinkage,
      nullptr, "data_ptr");
  data_ptr_global_->setInitializer(
      llvm::ConstantPointerNull::get(int8_ptr_type_));

  // Initialize the data tape using runtime library.
  llvm::FunctionType* create_tape_type =
      llvm::FunctionType::get(int8_ptr_type_, {}, false);
  llvm::FunctionCallee create_tape_func =
      module_->getOrInsertFunction("bf_create_tape", create_tape_type);
  llvm::Value* allocated_memory =
      builder_->CreateCall(create_tape_func, {}, "allocated_memory");
  builder_->CreateStore(allocated_memory, data_ptr_global_);

  // Declare external runtime library functions.
  llvm::FunctionType* putchar_func_type = llvm::FunctionType::get(
      builder_->getInt32Ty(), {builder_->getInt32Ty()}, false);
  putchar_func_ = module_->getOrInsertFunction("bf_putchar", putchar_func_type);

  llvm::FunctionType* getchar_func_type =
      llvm::FunctionType::get(builder_->getInt32Ty(), false);
  getchar_func_ = module_->getOrInsertFunction("bf_getc", getchar_func_type);

  llvm::FunctionType* child_func_ty =
      llvm::FunctionType::get(builder_->getVoidTy(), {int8_ptr_type_}, false);
  llvm::PointerType* child_func_ptr_ty =
      llvm::PointerType::get(child_func_ty, 0);
  llvm::FunctionType* fork_func_type = llvm::FunctionType::get(
      builder_->getVoidTy(), {child_func_ptr_ty, int8_ptr_type_}, false);
  fork_func_ = module_->getOrInsertFunction("bf_fork", fork_func_type);

  llvm::FunctionType* wait_threads_func_type =
      llvm::FunctionType::get(builder_->getVoidTy(), false);
  llvm::FunctionCallee wait_threads_func = module_->getOrInsertFunction(
      "bf_wait_for_threads", wait_threads_func_type);

  // Create all Brainfuck instruction implementation functions.
  create_ptr_inc_func();
  create_ptr_dec_func();
  create_val_inc_func();
  create_val_dec_func();
  create_output_func();
  create_input_func();
  create_bf_body_func();
  create_child_trampoline_func();

  // Create basic blocks for the Brainfuck program body.
  llvm::BasicBlock* body_entry_block =
      llvm::BasicBlock::Create(*context_, "entry", bf_body_func_);
  for (size_t i = 0; i < commands.size(); ++i) {
    block_addrs_.push_back(llvm::BasicBlock::Create(
        *context_, "inst_" + std::to_string(i), bf_body_func_));
  }
  llvm::BasicBlock* body_ret_block =
      llvm::BasicBlock::Create(*context_, "return", bf_body_func_);

  // Set up indirect branching for computed jumps.
  builder_->SetInsertPoint(body_entry_block);
  llvm::IndirectBrInst* indirect_br =
      builder_->CreateIndirectBr(bf_body_func_->arg_begin(), commands.size());
  for (auto* block : block_addrs_) {
    indirect_br->addDestination(block);
  }

  // Generate code for each Brainfuck instruction.
  for (size_t i = 0; i < commands.size(); ++i) {
    builder_->SetInsertPoint(block_addrs_[i]);
    llvm::BasicBlock* next_block =
        (i + 1 < commands.size()) ? block_addrs_[i + 1] : body_ret_block;

    switch (commands[i]) {
      case '>':
        builder_->CreateCall(ptr_inc_func_);
        builder_->CreateBr(next_block);
        break;
      case '<':
        builder_->CreateCall(ptr_dec_func_);
        builder_->CreateBr(next_block);
        break;
      case '+':
        builder_->CreateCall(val_inc_func_);
        builder_->CreateBr(next_block);
        break;
      case '-':
        builder_->CreateCall(val_dec_func_);
        builder_->CreateBr(next_block);
        break;
      case '.':
        builder_->CreateCall(output_func_);
        builder_->CreateBr(next_block);
        break;
      case ',':
        builder_->CreateCall(input_func_);
        builder_->CreateBr(next_block);
        break;
      case '[': {
        // Loop start: branch to next instruction if value is non-zero.
        llvm::BasicBlock* loop_end_block = (jump_map[i] + 1 < commands.size())
                                               ? block_addrs_[jump_map[i] + 1]
                                               : body_ret_block;
        llvm::Value* ptr =
            builder_->CreateLoad(int8_ptr_type_, data_ptr_global_, "ptr");
        llvm::Value* val =
            builder_->CreateLoad(builder_->getInt8Ty(), ptr, "val");
        llvm::Value* cond =
            builder_->CreateICmpNE(val, builder_->getInt8(0), "cond");
        builder_->CreateCondBr(cond, next_block, loop_end_block);
        break;
      }
      case ']':
        // Loop end: jump back to corresponding '[' instruction.
        builder_->CreateBr(block_addrs_[jump_map[i]]);
        break;
      case 'Y': {
        // Fork instruction: create child process and continue.
        // Parent must save pointer BEFORE fork to avoid race condition.
        llvm::Value* ptr_parent = builder_->CreateLoad(
            int8_ptr_type_, data_ptr_global_, "ptr_parent");

        llvm::Value* resume_addr =
            llvm::BlockAddress::get(bf_body_func_, next_block);
        builder_->CreateCall(fork_func_, {child_trampoline_func_, resume_addr});

        // Parent process: set current cell to 0 using saved pointer.
        builder_->CreateStore(builder_->getInt8(0), ptr_parent);
        builder_->CreateBr(next_block);
        break;
      }
    }
  }

  // Finalize the body function and main function.
  builder_->SetInsertPoint(body_ret_block);
  builder_->CreateRetVoid();

  builder_->SetInsertPoint(main_entry);
  llvm::Value* start_addr =
      llvm::BlockAddress::get(bf_body_func_, block_addrs_[0]);
  builder_->CreateCall(bf_body_func_, {start_addr});

  // Wait for all spawned threads to complete before exiting
  builder_->CreateCall(wait_threads_func);
  builder_->CreateRet(builder_->getInt32(0));

  // Verify generated functions are well-formed.
  llvm::verifyFunction(*main_func);
  llvm::verifyFunction(*bf_body_func_);

  // Write the generated LLVM IR to the output file.
  std::error_code ec;
  llvm::raw_fd_ostream dest_stream(dest, ec, llvm::sys::fs::OF_None);
  if (ec) {
    std::cerr << "Error opening output file: " << ec.message() << std::endl;
    return;
  }
  module_->print(dest_stream, nullptr);
}

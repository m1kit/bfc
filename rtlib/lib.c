// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdatomic.h>

#ifndef BF_TAPE_SIZE
#define BF_TAPE_SIZE 30000
#endif

// Brainfuck thread entry point signature
typedef void (*bf_body_t)(void*);

// Arguments passed to child threads
struct bf_fork_args_t {
  bf_body_t bf_body_func;  // The main Brainfuck body function
  void* resume_addr;       // Where to resume execution
  void* data_ptr_addr;     // Address of global data pointer
};

// Thread tracking for synchronization
static atomic_int active_thread_count = 0;
static pthread_mutex_t wait_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wait_cond = PTHREAD_COND_INITIALIZER;

// Child thread entry point - implements fork semantics directly
void* bf_child_thread(void* args) {
  struct bf_fork_args_t* fork_args = args;
  
  // Child fork semantics: increment pointer, set value to 1
  // Load current data pointer from global variable
  void** data_ptr_global = (void**)fork_args->data_ptr_addr;
  char* current_ptr = (char*)*data_ptr_global;
  char* new_ptr = current_ptr + 1;
  
  // Update global pointer and set cell value
  *data_ptr_global = new_ptr;
  *new_ptr = 1;
  
  // Continue execution from the resume point
  fork_args->bf_body_func(fork_args->resume_addr);
  
  free(fork_args);
  
  // Decrement thread count and signal completion
  if (atomic_fetch_sub(&active_thread_count, 1) == 1) {
    pthread_mutex_lock(&wait_mutex);
    pthread_cond_signal(&wait_cond);
    pthread_mutex_unlock(&wait_mutex);
  }
  
  return NULL;
}

// Create a child thread with Brainfuck fork semantics
void bf_fork(bf_body_t bf_body_func, void* resume_addr, void* data_ptr_addr) {
  pthread_t t;
  struct bf_fork_args_t* args = malloc(sizeof(*args));
  if (!args) {
    perror("malloc");
    return;
  }
  
  args->bf_body_func = bf_body_func;
  args->resume_addr = resume_addr;
  args->data_ptr_addr = data_ptr_addr;
  
  // Increment active thread count
  atomic_fetch_add(&active_thread_count, 1);
  
  if (pthread_create(&t, NULL, bf_child_thread, args) != 0) {
    perror("pthread_create");
    free(args);
    atomic_fetch_sub(&active_thread_count, 1);
    return;
  }
  
  // Detach since we track completion via atomic counter
  pthread_detach(t);
}

// Wait for all active threads to complete
void bf_wait_for_threads() {
  pthread_mutex_lock(&wait_mutex);
  while (atomic_load(&active_thread_count) > 0) {
    pthread_cond_wait(&wait_cond, &wait_mutex);
  }
  pthread_mutex_unlock(&wait_mutex);
}

int bf_getc() { return getc(stdin); }

int bf_putchar(int c) { return putchar(c); }

void* bf_create_tape() { return calloc(BF_TAPE_SIZE, 1); }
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

typedef void (*bf_thread_entry_t)(void*);

struct thread_args_t {
  bf_thread_entry_t entry;
  void* arg;
};

// Thread tracking using atomic counter
static atomic_int active_thread_count = 0;
static pthread_mutex_t wait_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t wait_cond = PTHREAD_COND_INITIALIZER;

void* thread_starter(void* args) {
  struct thread_args_t* thread_args = args;
  thread_args->entry(thread_args->arg);
  free(thread_args);
  
  // Decrement active thread count and signal if this was the last thread
  if (atomic_fetch_sub(&active_thread_count, 1) == 1) {
    pthread_mutex_lock(&wait_mutex);
    pthread_cond_signal(&wait_cond);
    pthread_mutex_unlock(&wait_mutex);
  }
  
  return NULL;
}

void bf_fork(bf_thread_entry_t child_entry, void* resume_addr) {
  pthread_t t;
  struct thread_args_t* args = malloc(sizeof(*args));
  if (!args) {
    perror("malloc");
    return;
  }
  args->entry = child_entry;
  args->arg = resume_addr;
  
  // Increment thread count before creating thread
  atomic_fetch_add(&active_thread_count, 1);
  
  if (pthread_create(&t, NULL, thread_starter, args) != 0) {
    perror("pthread_create");
    free(args);
    atomic_fetch_sub(&active_thread_count, 1);
    return;
  }
  
  // Detach thread since we're tracking via atomic counter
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
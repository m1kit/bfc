// Copyright 2025 Mikihito Matsuura
// Use of this source code is governed by a MIT license that can be
// found in the LICENSE.md file.

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#ifndef BF_TAPE_SIZE
#define BF_TAPE_SIZE 30000
#endif

int bf_getc() {
  return getc(stdin);
}

int bf_putchar(int c) {
  return putchar(c);
}

pid_t bf_fork() {
  return fork();
}

void* bf_create_tape() {
  return calloc(BF_TAPE_SIZE, 1);
}

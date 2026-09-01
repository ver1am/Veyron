#pragma once

#include "c_types.h"

#define MAX_TASKS 5
#define MAX_PRIO  5

// ASM
void savestack();
void restorestack();
void* getsp();
void setsp(void*);

void wdt();

// Setup
extern void user_setup();

// Base of OS
void timer();

// Make in user_setup
// Priority: 0-MAX_PRIO
void setTask(void (*taskfunc)(),uint8_t priority);
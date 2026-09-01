#include "RTOS/RTOS.h"

#include "libs/interuptions.h"

extern "C" void yield();

void wdt() {
    yield();
}

void jump_to(void* address) __attribute__((noreturn));

void jump_to(void* address) {
    __asm__ volatile (
        "jx %0"
        :
        : "r" (address)
    );
    __builtin_unreachable();
}

// a1 xtensa is stackpointer
void setsp(void* sp) {
    __asm__ volatile (
        "mov a1,%0"
        :
        : "r" (sp)
    );
}

void* getsp() {
    void* sp;
    __asm__ volatile (
        "mov %0,a1"
        : "=r" (sp)
    );
    return sp;
}

// 01.09.2026 В 10-В классе
void savestack(void) {
    __asm__ volatile (
        "addi sp, sp, -64\n\t"
        "s32i a0, sp, 0\n\t"
        "s32i a2, sp, 4\n\t"
        "s32i a3, sp, 8\n\t"
        "s32i a4, sp, 12\n\t"
        "s32i a5, sp, 16\n\t"
        "s32i a6, sp, 20\n\t"
        "s32i a7, sp, 24\n\t"
        "s32i a8, sp, 28\n\t"
        "s32i a9, sp, 32\n\t"
        "s32i a10, sp, 36\n\t"
        "s32i a11, sp, 40\n\t"
        "s32i a12, sp, 44\n\t"
        "s32i a13, sp, 48\n\t"
        "s32i a14, sp, 52\n\t"
        "s32i a15, sp, 56"
        :
        :
        : "memory"
    );
}

void restorestack(void) {
    __asm__ volatile (
        "l32i a15, sp, 56\n\t"
        "l32i a14, sp, 52\n\t"
        "l32i a13, sp, 48\n\t"
        "l32i a12, sp, 44\n\t"
        "l32i a11, sp, 40\n\t"
        "l32i a10, sp, 36\n\t"
        "l32i a9, sp, 32\n\t"
        "l32i a8, sp, 28\n\t"
        "l32i a7, sp, 24\n\t"
        "l32i a6, sp, 20\n\t"
        "l32i a5, sp, 16\n\t"
        "l32i a4, sp, 12\n\t"
        "l32i a3, sp, 8\n\t"
        "l32i a2, sp, 4\n\t"
        "l32i a0, sp, 0\n\t"
        "addi sp, sp, 64"
        :
        :
        : "memory"
    );
}

extern "C" void setup() 
{
    intr::setattach(ETS::TIMER1,
        timer,
        {.timer = 
            {.div = 2,.inttype = 0,.loop = 1,.set = 312}
        }); // Every 1ms

    user_setup();
}

extern "C" void loop() 
{

}
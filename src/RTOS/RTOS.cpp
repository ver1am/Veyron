#include "RTOS/RTOS.h"

enum task_status_t {
    READY,    // Надо заходить
    RUNNING, // Запущен
    BLOCKED, // У задачи таймер
    EMPTY,   // Задачи нет
};

struct TASK_t {
    task_status_t status;
    uint8_t priority; // 0-MAX_PRIO
    
    void (*task)();
    void* stack;
} tasks[MAX_TASKS] = {};


TASK_t* currenttask = NULL;

void timer() {
    wdt();

    if (currenttask != NULL && currenttask->status == RUNNING) {
        savestack();
        currenttask->stack = getsp();
    }

    // Sort for prio / READY
    for (uint8_t i = 0; i < MAX_TASKS; i++) {
        if (tasks[i].status == READY || tasks[i].status == RUNNING) {
            if (currenttask != nullptr) {
                // If prio ==, switches
                currenttask = currenttask->priority > tasks[i].priority ? currenttask : &tasks[i];
                continue;
            }
            currenttask = &tasks[i];
        }
    }

    // Task available, not started
    if (currenttask->status == READY) {
        currenttask->status = RUNNING;
        currenttask->task();
        return;
    }

    // Task already started
    setsp(currenttask->stack);
    restorestack();
}

// Priority: 0-MAX_PRIO
void setTask(void (*taskfunc)(),uint8_t priority) {
    for (uint8_t task = 0;task < MAX_TASKS;task++) {
        if (tasks[task].status == EMPTY) {
            tasks[task].status = READY;
            tasks[task].task = taskfunc;
            tasks[task].priority = priority;
        }
    }
}
#ifndef _THREAD_H_
#define _THREAD_H_

#include <cpu.h>
#include <spinlock.h>
#include <stdint.h>
#include <stddef.h>

#define THREAD_NAME_MAX_LEN 32
#define THREAD_MAX_ID (uint16_t-1)

#define THREAD_DEFAULT_STACK_SIZE   0x10000

typedef enum {
    NEW, //Not sure if needed
    INIT,
    RUN,
    READY,
    SLEEP,
    WAIT,
    BLOCKING,
    DEAD
} thread_status;

typedef struct thread_t thread_t;

#include <task.h>

/**
 * \brief Struct that contains the thread information
 */
struct thread_t {
    uint16_t tid;
    char thread_name[THREAD_NAME_MAX_LEN];
    uintptr_t stack;
    struct task_t* parent_task;
    thread_status status;
    size_t ticks;
    cpu_status_t *execution_frame;
    size_t wakeup_time;
    thread_t* next_sibling; /**< This is the list of siblings of the current thread (belonging to the same task */
    thread_t* next; /**< This is the thread list used by scheduler */
    uintptr_t* rsp0;
    
    int exit_code; // This will be used by parent tasks in case they want to retrieve the exit code
};

/**
 * \brief Struct for thread condition variables
 */
struct thread_condition_var {
    spinlock_t *lock;
    thread_t *waiting_threads;
    bool *satisfied;
    bool *status
};

typedef struct thread_condition_var thread_cond_t;

extern size_t next_thread_id;

thread_t* create_thread(char* thread_name, void (*_entry_point)(void *) , void* arg, struct task_t* parent_task, bool is_supervisor, bool is_elf);
void thread_execution_wrapper( void (*)(void *), void*);
void thread_suicide_trap();
void thread_sleep(size_t millis);
void thread_wakeup(thread_t* thread);

/******* CONDITION VARIABLE SECTION *******/
int thread_condition_variable_init(thread_cond_t* cond_var);
int thread_condition_variable_wait(thread_cond_t* cond_var);
int thread_condition_variable_signal(thread_cond_t* cond_var);
int thread_condition_variable_broadcast(thread_cond_t* cond_var);
int thread_condition_variable_destroy(thread_cond_t* cond_var);
void thread_swap_queue(thread_t *new_queue);
/******************************************/

char *get_thread_status(thread_t *thread);
void idle(void *c);

// Functions below are for tests purposes
void noop(void *c);

#endif

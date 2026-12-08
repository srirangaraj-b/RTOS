---
aliases:
- RTOS Beginner's Guide
- FreeRTOS and Zephyr Comparison
created: 2026-12-07
level: beginner-to-intermediate
status: evergreen
tags:
- embedded-systems
- rtos
- freertos
- zephyr
- firmware
- learning-notes
title: RTOS Handbook \| FreeRTOS vs Zephyr
---

# 🧭 RTOS Handbook: FreeRTOS vs Zephyr

> \[!abstract\] About this note A practical, side-by-side reference for
> learning **50 core RTOS concepts** using FreeRTOS and Zephyr. Each
> topic combines a short explanation with C examples, configuration
> notes, and embedded-development guidance.
>
> **Best way to use this note:** read one concept, compare both APIs,
> then build and test the example on your target board. API availability
> and configuration can vary by RTOS version, architecture, and board.

> \[!info\] Obsidian tip This note uses Obsidian callouts, YAML
> properties, heading links, and internal-link-friendly topic names. Use
> the Outline pane to jump between concepts, or search for a topic such
> as `Deadlocks`, `Mutex`, or `ISR`.

## 🗂️ Note map

-   \[\[#Quick comparison\|Quick comparison\]\]
-   \[\[#Headers used in examples\|Headers used in examples\]\]
-   \[\[#Table of contents\|50-topic index\]\]
-   \[\[#Appendix Quick cheat sheet\|Quick API cheat sheet\]\]
-   \[\[#Golden rules\|Golden rules\]\]

------------------------------------------------------------------------

> **Quick differences to remember**
>
>   -------------------------------------------------------------------------
>                           FreeRTOS                  Zephyr
>   ----------------------- ------------------------- -----------------------
>   Unit of work            **Task**                  **Thread**
>
>   Priority                **Higher number = more    **Lower number = more
>                           important**               important** (negative =
>                                                     cooperative)
>
>   Time units              Ticks                     `K_MSEC(ms)`,
>                           (`pdMS_TO_TICKS(ms)`)     `K_FOREVER`,
>                                                     `K_NO_WAIT`
>
>   Configuration           `FreeRTOSConfig.h`        `prj.conf` (Kconfig) +
>                                                     devicetree
>
>   Scheduler start         You call                  Starts automatically
>                           `vTaskStartScheduler()`   before `main()`
>
>   Header                  `FreeRTOS.h`, `task.h`,   `<zephyr/kernel.h>`
>                           ...                       
>   -------------------------------------------------------------------------

**Headers used in all examples**

``` c
/* FreeRTOS */
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "queue.h"
#include "event_groups.h"
#include "timers.h"
```

``` c
/* Zephyr */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
```

------------------------------------------------------------------------

## Table of contents

1.  [RTOS Basics](#1-rtos-basics)
2.  [Tasks](#2-tasks) · 3. [Task Creation](#3-task-creation) · 4. [Task
    Deletion](#4-task-deletion) · 5. [Task
    Scheduling](#5-task-scheduling) · 6. [Task States](#6-task-states)
    · 7. [Task Priority](#7-task-priority)
3.  [Preemptive Scheduling](#8-preemptive-scheduling) · 9. [Cooperative
    Scheduling](#9-cooperative-scheduling) · 10. [Context
    Switching](#10-context-switching) · 11. [Tick Timer](#11-tick-timer)
    · 12. [Task Delay](#12-task-delay) · 13. [Suspension and
    Resumption](#13-task-suspension-and-resumption)
4.  [Task Synchronization](#14-task-synchronization) · 15.
    [Semaphores](#15-semaphores) · 16. [Binary
    Semaphore](#16-binary-semaphore) · 17. [Counting
    Semaphore](#17-counting-semaphore) · 18. [Mutex](#18-mutex) · 19.
    [Recursive Mutex](#19-recursive-mutex)
5.  [Queue Management](#20-queue-management) · 21. [Message
    Queues](#21-message-queues) · 22. [Event Groups](#22-event-groups)
    · 23. [Software Timers](#23-software-timers)
6.  [Interrupt Handling](#24-interrupt-handling) · 25.
    [ISR](#25-isr-interrupt-service-routine) · 26. [Deferred Interrupt
    Processing](#26-deferred-interrupt-processing) · 27. [Critical
    Sections](#27-critical-sections)
7.  [Resource Sharing](#28-resource-sharing) · 29. [Race
    Conditions](#29-race-conditions) · 30. [Deadlocks](#30-deadlocks)
    · 31. [Priority Inversion](#31-priority-inversion) · 32. [Priority
    Inheritance](#32-priority-inheritance) · 33.
    [Starvation](#33-starvation)
8.  [Watchdog Timer](#34-watchdog-timer) · 35. [Memory
    Management](#35-memory-management) · 36. [Stack
    Management](#36-stack-management) · 37. [Heap
    Management](#37-heap-management) · 38. [Static
    Allocation](#38-static-memory-allocation) · 39. [Dynamic
    Allocation](#39-dynamic-memory-allocation)
9.  [Task Notifications](#40-task-notifications) · 41. [Multi-Core
    Scheduling](#41-multi-core-scheduling) · 42. [Idle
    Task](#42-idle-task) · 43. [Tickless Idle](#43-tickless-idle) · 44.
    [Power Management](#44-power-management) · 45. [RTOS
    Configuration](#45-rtos-configuration)
10. [Real-Time Constraints](#46-real-time-constraints) · 47.
    [Deterministic Execution](#47-deterministic-execution) · 48.
    [WCET](#48-worst-case-execution-time-wcet) · 49.
    [Latency](#49-latency) · 50. [Jitter](#50-jitter)

------------------------------------------------------------------------

## 1. RTOS Basics

An **RTOS (Real-Time Operating System)** lets you split your firmware
into independent pieces (tasks/threads) and guarantees that important
work runs **on time**. Instead of one giant `while(1)` loop, you write
small, focused tasks and the **scheduler** decides who runs.

    Without RTOS:  while(1){ readSensor(); updateLCD(); sendUART(); }   <- one slow job delays everything
    With RTOS:     [Sensor task] [LCD task] [UART task]                 <- scheduler switches between them

**Minimal program**

``` c
/* FreeRTOS */
void vBlink(void *pv) { for(;;) { toggle_led(); vTaskDelay(pdMS_TO_TICKS(500)); } }

int main(void) {
    hardware_init();
    xTaskCreate(vBlink, "Blink", 128, NULL, 1, NULL);
    vTaskStartScheduler();          /* never returns */
    for(;;);
}
```

``` c
/* Zephyr */
void blink(void *a, void *b, void *c) { while (1) { toggle_led(); k_msleep(500); } }
K_THREAD_DEFINE(blink_tid, 512, blink, NULL, NULL, NULL, 5, 0, 0);

int main(void) { return 0; }       /* threads already running */
```

------------------------------------------------------------------------

## 2. Tasks

A **task** (FreeRTOS) or **thread** (Zephyr) is a function that runs
forever, as if it owned the CPU. It must **never return** (in FreeRTOS)
and should **block** (sleep/wait) so others can run.

``` c
/* FreeRTOS: task signature */
void vMyTask(void *pvParameters)
{
    for (;;) {
        /* do work */
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
```

``` c
/* Zephyr: thread entry signature (3 params, usually unused) */
void my_thread(void *p1, void *p2, void *p3)
{
    while (1) {
        /* do work */
        k_msleep(100);
    }
}
```

------------------------------------------------------------------------

## 3. Task Creation

``` c
/* FreeRTOS */
TaskHandle_t hTask;
BaseType_t ok = xTaskCreate(
    vMyTask,        /* function            */
    "MyTask",       /* name (for debug)    */
    256,            /* stack size in WORDS */
    NULL,           /* parameter           */
    2,              /* priority            */
    &hTask);        /* handle (or NULL)    */
```

``` c
/* Zephyr, method 1: compile-time (easiest) */
#define STACK_SIZE 1024
#define PRIORITY   5
K_THREAD_DEFINE(my_tid, STACK_SIZE, my_thread, NULL, NULL, NULL, PRIORITY, 0, 0);
/*                name   stack       entry      p1    p2    p3    prio      opts delay(ms) */

/* Zephyr, method 2: at run time */
K_THREAD_STACK_DEFINE(my_stack, STACK_SIZE);
static struct k_thread my_thread_data;

k_tid_t tid = k_thread_create(&my_thread_data, my_stack,
                              K_THREAD_STACK_SIZEOF(my_stack),
                              my_thread, NULL, NULL, NULL,
                              PRIORITY, 0, K_NO_WAIT);
k_thread_name_set(tid, "my_thread");
```

------------------------------------------------------------------------

## 4. Task Deletion

``` c
/* FreeRTOS */
vTaskDelete(hTask);     /* delete another task */
vTaskDelete(NULL);      /* delete myself       */
```

``` c
/* Zephyr */
k_thread_abort(tid);            /* kill a thread (or yourself with k_current_get()) */
/* A thread that simply returns from its entry function also ends cleanly. */
```

> 💡 Deleting a task that holds a mutex is dangerous. Release resources
> first.

------------------------------------------------------------------------

## 5. Task Scheduling

The **scheduler** picks which ready task runs next: always the
**highest-priority ready** one. Equal priorities can share time
(round-robin).

``` c
/* FreeRTOS: you start it */
vTaskStartScheduler();

/* Pause scheduling temporarily (no task switches) */
vTaskSuspendAll();
/* ... short work ... */
xTaskResumeAll();
```

``` c
/* Zephyr: starts by itself. Lock/unlock the scheduler like this: */
k_sched_lock();
/* ... short work, no other thread can preempt ... */
k_sched_unlock();
```

------------------------------------------------------------------------

## 6. Task States

              +--------+  scheduler picks   +---------+
              | READY  | -----------------> | RUNNING |
              +--------+ <----------------- +---------+
                 ^   ^     preempted/yield     |    |
       event/    |   |                         |    | delay / wait
       timeout   |   +--- resume ---+          |    v
              +---------+       +-----------+ |
              | BLOCKED |       | SUSPENDED | <+ (suspended by code)
              +---------+       +-----------+

``` c
/* FreeRTOS */
eTaskState s = eTaskGetState(hTask);   /* eRunning, eReady, eBlocked, eSuspended, eDeleted */
```

``` c
/* Zephyr (needs CONFIG_THREAD_MONITOR=y) */
char buf[32];
k_thread_state_str(tid, buf, sizeof(buf));
printk("state: %s\n", buf);
```

------------------------------------------------------------------------

## 7. Task Priority

``` c
/* FreeRTOS: bigger number = MORE important (0 is the idle task) */
xTaskCreate(vCritical, "Crit", 256, NULL, 4, NULL);
xTaskCreate(vNormal,   "Norm", 256, NULL, 2, NULL);
vTaskPrioritySet(hTask, 3);
UBaseType_t p = uxTaskPriorityGet(hTask);
```

``` c
/* Zephyr: SMALLER number = MORE important */
K_THREAD_DEFINE(crit_tid, 1024, crit_fn, NULL, NULL, NULL, 1, 0, 0);
K_THREAD_DEFINE(norm_tid, 1024, norm_fn, NULL, NULL, NULL, 7, 0, 0);
k_thread_priority_set(norm_tid, 3);
int p = k_thread_priority_get(norm_tid);
```

------------------------------------------------------------------------

## 8. Preemptive Scheduling

A higher-priority task that becomes ready **immediately interrupts** the
running lower-priority one.

``` c
/* FreeRTOS: FreeRTOSConfig.h */
#define configUSE_PREEMPTION            1
#define configUSE_TIME_SLICING          1   /* equal-priority tasks take turns each tick */
```

    # Zephyr: prj.conf. Threads with priority >= 0 are preemptible by default
    CONFIG_TIMESLICING=y
    CONFIG_TIMESLICE_SIZE=10        # ms
    CONFIG_TIMESLICE_PRIORITY=0

``` c
/* Zephyr: run-time time slicing for priorities >= 0 */
k_sched_time_slice_set(10, 0);   /* 10 ms, from priority 0 and lower importance */
```

------------------------------------------------------------------------

## 9. Cooperative Scheduling

Tasks switch **only when they choose to** (by yielding or blocking).
Simpler, but one greedy task can block everyone.

``` c
/* FreeRTOS: FreeRTOSConfig.h */
#define configUSE_PREEMPTION   0

/* in a task: hand over the CPU */
taskYIELD();
```

``` c
/* Zephyr: negative priority = cooperative thread */
K_THREAD_DEFINE(coop_tid, 1024, coop_fn, NULL, NULL, NULL, K_PRIO_COOP(2), 0, 0);

/* in a thread: hand over the CPU */
k_yield();
```

------------------------------------------------------------------------

## 10. Context Switching

When the scheduler switches tasks it **saves** the CPU registers of the
old one and **restores** the registers of the new one. It is automatic.
You only trigger it indirectly.

``` c
/* FreeRTOS: ways a switch happens */
taskYIELD();                    /* I volunteer to switch   */
vTaskDelay(10);                 /* I block, so switch      */
xSemaphoreGive(sem);            /* may wake a higher task  */
```

``` c
/* Zephyr */
k_yield();
k_msleep(10);
k_sem_give(&sem);
```

> 💡 Context switches cost time. Fewer, longer-lived tasks beat many
> tiny ones.

------------------------------------------------------------------------

## 11. Tick Timer

The **tick** is the RTOS heartbeat: a periodic timer interrupt (usually
1 ms) that drives delays, timeouts, and time slicing.

``` c
/* FreeRTOS: FreeRTOSConfig.h */
#define configTICK_RATE_HZ   1000   /* 1 tick = 1 ms */

TickType_t now = xTaskGetTickCount();
TickType_t ticks = pdMS_TO_TICKS(250);   /* ms -> ticks */
```

    # Zephyr: prj.conf
    CONFIG_SYS_CLOCK_TICKS_PER_SEC=1000

``` c
int64_t ms    = k_uptime_get();          /* ms since boot    */
int64_t ticks = k_uptime_ticks();        /* ticks since boot */
uint32_t cyc  = k_cycle_get_32();        /* hardware cycles  */
```

------------------------------------------------------------------------

## 12. Task Delay

Delay = "put me to sleep so others can run".

``` c
/* FreeRTOS */
vTaskDelay(pdMS_TO_TICKS(500));          /* sleep ~500 ms from now */

/* Fixed period (no drift): wakes every 500 ms exactly */
TickType_t last = xTaskGetTickCount();
for (;;) {
    do_work();
    vTaskDelayUntil(&last, pdMS_TO_TICKS(500));
}
```

``` c
/* Zephyr */
k_msleep(500);                           /* sleep 500 ms */
k_sleep(K_SECONDS(1));                   /* sleep 1 s    */
k_busy_wait(50);                         /* spin 50 us. Does NOT yield! */

/* Fixed period (no drift) */
int64_t next = k_uptime_get();
while (1) {
    do_work();
    next += 500;
    k_sleep(K_TIMEOUT_ABS_MS(next));
}
```

------------------------------------------------------------------------

## 13. Task Suspension and Resumption

``` c
/* FreeRTOS (needs INCLUDE_vTaskSuspend 1) */
vTaskSuspend(hTask);           /* freeze it indefinitely */
vTaskResume(hTask);            /* wake it up             */
vTaskSuspend(NULL);            /* suspend myself         */
```

``` c
/* Zephyr */
k_thread_suspend(tid);
k_thread_resume(tid);

/* Create a thread that does NOT start yet, then start it later */
K_THREAD_DEFINE(late_tid, 1024, late_fn, NULL, NULL, NULL, 5, 0, -1);  /* delay -1 = wait */
k_thread_start(late_tid);
```

------------------------------------------------------------------------

## 14. Task Synchronization

**Synchronization** = making one task wait for another ("tell me when
data is ready"). Tools: semaphores, event groups, notifications, queues.

    Task A (producer)  --- give / signal --->  Task B (consumer waits)

Pick the tool:

  Need            FreeRTOS                          Zephyr
  --------------- --------------------------------- ----------------------
  Simple signal   Binary semaphore / notification   `k_sem`
  Count events    Counting semaphore                `k_sem` (limit \> 1)
  Protect data    Mutex                             `k_mutex`
  Pass data       Queue                             `k_msgq` / `k_fifo`
  Many flags      Event group                       `k_event`

------------------------------------------------------------------------

## 15. Semaphores

A semaphore is a **counter** with two actions: **give** (increase) and
**take** (decrease, or wait if zero).

``` c
/* FreeRTOS */
SemaphoreHandle_t sem = xSemaphoreCreateBinary();
xSemaphoreGive(sem);
xSemaphoreTake(sem, portMAX_DELAY);
```

``` c
/* Zephyr */
K_SEM_DEFINE(my_sem, 0, 1);      /* initial=0, max=1 */
k_sem_give(&my_sem);
k_sem_take(&my_sem, K_FOREVER);
```

------------------------------------------------------------------------

## 16. Binary Semaphore

Only two values: 0 or 1. Used as a **signal** ("event happened").

``` c
/* FreeRTOS */
SemaphoreHandle_t xSignal;

void vWaiter(void *pv) {
    for (;;) {
        if (xSemaphoreTake(xSignal, portMAX_DELAY) == pdTRUE) {
            printf("Got the signal!\n");
        }
    }
}
void vSender(void *pv) {
    for (;;) { vTaskDelay(pdMS_TO_TICKS(1000)); xSemaphoreGive(xSignal); }
}
/* in main: xSignal = xSemaphoreCreateBinary(); */
```

``` c
/* Zephyr */
K_SEM_DEFINE(signal_sem, 0, 1);

void waiter(void *a, void *b, void *c) {
    while (1) {
        k_sem_take(&signal_sem, K_FOREVER);
        printk("Got the signal!\n");
    }
}
void sender(void *a, void *b, void *c) {
    while (1) { k_msleep(1000); k_sem_give(&signal_sem); }
}
```

------------------------------------------------------------------------

## 17. Counting Semaphore

Counts multiple events or manages a **pool of N resources** (e.g. 3
buffers).

``` c
/* FreeRTOS */
SemaphoreHandle_t pool = xSemaphoreCreateCounting(3, 3);   /* max 3, start 3 */
xSemaphoreTake(pool, portMAX_DELAY);   /* grab one slot   */
/* ... use buffer ... */
xSemaphoreGive(pool);                  /* return the slot */
```

``` c
/* Zephyr */
K_SEM_DEFINE(pool, 3, 3);              /* initial 3, max 3 */
k_sem_take(&pool, K_FOREVER);
/* ... use buffer ... */
k_sem_give(&pool);
int free_slots = k_sem_count_get(&pool);
```

------------------------------------------------------------------------

## 18. Mutex

A **mutex** protects a shared resource: only **one task at a time** may
hold it. The task that locks it must unlock it.

``` c
/* FreeRTOS */
SemaphoreHandle_t xMutex;               /* xMutex = xSemaphoreCreateMutex(); */

if (xSemaphoreTake(xMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
    /* critical work: use UART / shared variable */
    xSemaphoreGive(xMutex);
}
```

``` c
/* Zephyr */
K_MUTEX_DEFINE(my_mutex);

if (k_mutex_lock(&my_mutex, K_MSEC(100)) == 0) {
    /* critical work */
    k_mutex_unlock(&my_mutex);
}
```

> ⚠️ Never lock a mutex from an ISR.

------------------------------------------------------------------------

## 19. Recursive Mutex

The **same task** can lock it multiple times without deadlocking itself
(it must unlock the same number of times).

``` c
/* FreeRTOS (configUSE_RECURSIVE_MUTEXES 1) */
SemaphoreHandle_t xRMutex = xSemaphoreCreateRecursiveMutex();

void outer(void) {
    xSemaphoreTakeRecursive(xRMutex, portMAX_DELAY);
    inner();                                   /* locks again: OK */
    xSemaphoreGiveRecursive(xRMutex);
}
void inner(void) {
    xSemaphoreTakeRecursive(xRMutex, portMAX_DELAY);
    /* ... */
    xSemaphoreGiveRecursive(xRMutex);
}
```

``` c
/* Zephyr: k_mutex is ALWAYS recursive, nothing special needed */
K_MUTEX_DEFINE(m);
void outer(void) { k_mutex_lock(&m, K_FOREVER); inner(); k_mutex_unlock(&m); }
void inner(void) { k_mutex_lock(&m, K_FOREVER); /* ... */ k_mutex_unlock(&m); }
```

------------------------------------------------------------------------

## 20. Queue Management

A **queue** is a thread-safe FIFO pipe: one task **sends** data, another
**receives** it.

``` c
/* FreeRTOS: queue of 5 ints */
QueueHandle_t xQ = xQueueCreate(5, sizeof(int));

int tx = 42;
xQueueSend(xQ, &tx, pdMS_TO_TICKS(100));       /* wait up to 100 ms if full  */

int rx;
if (xQueueReceive(xQ, &rx, portMAX_DELAY) == pdTRUE) { printf("%d\n", rx); }
```

``` c
/* Zephyr: k_fifo (linked-list queue, item's first word is reserved) */
struct my_item {
    void *fifo_reserved;      /* REQUIRED first field, used by the kernel */
    int   value;
};
K_FIFO_DEFINE(my_fifo);

static struct my_item item = { .value = 42 };
k_fifo_put(&my_fifo, &item);

struct my_item *p = k_fifo_get(&my_fifo, K_FOREVER);
printk("%d\n", p->value);
```

------------------------------------------------------------------------

## 21. Message Queues

Queues that copy **fixed-size messages** (structs). Zephyr's `k_msgq` is
the closest match to FreeRTOS queues.

``` c
/* FreeRTOS */
typedef struct { uint8_t id; float temp; } Msg_t;
QueueHandle_t xMsgQ = xQueueCreate(10, sizeof(Msg_t));

Msg_t m = { .id = 1, .temp = 25.5f };
xQueueSend(xMsgQ, &m, 0);                         /* 0 = don't wait */

Msg_t r;
xQueueReceive(xMsgQ, &r, portMAX_DELAY);
```

``` c
/* Zephyr */
struct msg { uint8_t id; float temp; };
K_MSGQ_DEFINE(my_msgq, sizeof(struct msg), 10, 4);   /* size, count, align */

struct msg m = { .id = 1, .temp = 25.5f };
k_msgq_put(&my_msgq, &m, K_NO_WAIT);

struct msg r;
k_msgq_get(&my_msgq, &r, K_FOREVER);
uint32_t used = k_msgq_num_used_get(&my_msgq);
```

------------------------------------------------------------------------

## 22. Event Groups

A set of **bit flags**. A task can wait for one bit, any bit, or **all**
bits.

``` c
/* FreeRTOS */
#define BIT_WIFI  (1 << 0)
#define BIT_SENSOR (1 << 1)
EventGroupHandle_t xEvt = xEventGroupCreate();

xEventGroupSetBits(xEvt, BIT_WIFI);               /* from another task */

EventBits_t got = xEventGroupWaitBits(
    xEvt, BIT_WIFI | BIT_SENSOR,
    pdTRUE,           /* clear bits on exit    */
    pdTRUE,           /* wait for ALL the bits */
    portMAX_DELAY);
```

``` c
/* Zephyr (CONFIG_EVENTS=y) */
#define EV_WIFI   BIT(0)
#define EV_SENSOR BIT(1)
K_EVENT_DEFINE(my_ev);

k_event_post(&my_ev, EV_WIFI);

uint32_t got = k_event_wait_all(&my_ev, EV_WIFI | EV_SENSOR, true /*reset*/, K_FOREVER);
/* any one bit: k_event_wait(&my_ev, mask, reset, timeout); */
```

------------------------------------------------------------------------

## 23. Software Timers

Run a function **after a delay** or **repeatedly**, without dedicating a
task to it.

``` c
/* FreeRTOS (configUSE_TIMERS 1). Callback runs in the Timer Service Task */
void vTimerCb(TimerHandle_t t) { toggle_led(); }

TimerHandle_t xT = xTimerCreate("T", pdMS_TO_TICKS(1000),
                                pdTRUE,        /* auto-reload (repeat) */
                                NULL, vTimerCb);
xTimerStart(xT, 0);
xTimerStop(xT, 0);
```

``` c
/* Zephyr. Expiry function runs in ISR context: keep it SHORT */
void expiry_fn(struct k_timer *t) { toggle_led(); }
K_TIMER_DEFINE(my_timer, expiry_fn, NULL);

k_timer_start(&my_timer, K_MSEC(1000), K_MSEC(1000));   /* first delay, period */
k_timer_stop(&my_timer);
```

------------------------------------------------------------------------

## 24. Interrupt Handling

Hardware interrupts need **fast** handling. Rule: do the **minimum** in
the ISR, then wake a task.

``` c
/* FreeRTOS: ISRs come from your MCU vendor (e.g. STM32 HAL). 
   Inside them, use ONLY the *FromISR functions */
void EXTI0_IRQHandler(void) {
    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
}
```

``` c
/* Zephyr: GPIO interrupt with a callback */
static const struct gpio_dt_spec btn = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback btn_cb;

void btn_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins) {
    /* runs in ISR context */
}

gpio_pin_configure_dt(&btn, GPIO_INPUT);
gpio_pin_interrupt_configure_dt(&btn, GPIO_INT_EDGE_TO_ACTIVE);
gpio_init_callback(&btn_cb, btn_isr, BIT(btn.pin));
gpio_add_callback(btn.port, &btn_cb);
```

------------------------------------------------------------------------

## 25. ISR (Interrupt Service Routine)

An ISR is a function that the hardware calls when an event happens.

**ISR rules** - ✅ Be short and fast - ✅ Use ISR-safe calls only - ❌
No `vTaskDelay` / `k_msleep`, no mutex, no blocking

``` c
/* FreeRTOS: ISR-safe API ends with FromISR */
void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(xSignal, &woken);
    portYIELD_FROM_ISR(woken);          /* switch now if a higher task woke up */
}
```

``` c
/* Zephyr: k_sem_give, k_msgq_put(K_NO_WAIT), k_work_submit are ISR-safe */
void btn_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    k_sem_give(&signal_sem);            /* no "FromISR" variant needed */
}
```

------------------------------------------------------------------------

## 26. Deferred Interrupt Processing

Split the work: the **ISR** only grabs the urgent bit, a **task** does
the heavy lifting later.

    Interrupt --> ISR (2 us: give semaphore) --> Handler task wakes --> does the long processing

``` c
/* FreeRTOS */
void vHandlerTask(void *pv) {
    for (;;) {
        xSemaphoreTake(xSignal, portMAX_DELAY);
        process_data();                 /* the heavy part */
    }
}
/* ISR: xSemaphoreGiveFromISR(xSignal, &woken); portYIELD_FROM_ISR(woken); */
```

``` c
/* Zephyr: work queue (system workqueue thread runs the handler) */
void work_handler(struct k_work *w) { process_data(); }
K_WORK_DEFINE(my_work, work_handler);

void btn_isr(const struct device *d, struct gpio_callback *cb, uint32_t pins) {
    k_work_submit(&my_work);            /* safe from ISR */
}
```

------------------------------------------------------------------------

## 27. Critical Sections

A **critical section** briefly disables interrupts (or the scheduler) so
code runs **uninterrupted**. Keep it a few microseconds.

``` c
/* FreeRTOS */
taskENTER_CRITICAL();
shared_counter++;
taskEXIT_CRITICAL();

/* inside an ISR: */
UBaseType_t s = taskENTER_CRITICAL_FROM_ISR();
shared_counter++;
taskEXIT_CRITICAL_FROM_ISR(s);
```

``` c
/* Zephyr */
unsigned int key = irq_lock();          /* disable interrupts */
shared_counter++;
irq_unlock(key);                        /* restore            */

/* Or only stop thread switching (interrupts still run): */
k_sched_lock(); /* ... */ k_sched_unlock();
```

------------------------------------------------------------------------

## 28. Resource Sharing

When two tasks use the same resource (UART, I2C bus, global variable),
protect it with a **mutex**.

``` c
/* FreeRTOS: only one task prints at a time */
void safe_print(const char *s) {
    xSemaphoreTake(xUartMutex, portMAX_DELAY);
    uart_send(s);
    xSemaphoreGive(xUartMutex);
}
```

``` c
/* Zephyr */
K_MUTEX_DEFINE(uart_mutex);

void safe_print(const char *s) {
    k_mutex_lock(&uart_mutex, K_FOREVER);
    uart_send(s);
    k_mutex_unlock(&uart_mutex);
}
```

------------------------------------------------------------------------

## 29. Race Conditions

A **race condition** is when the result depends on who runs first.
`counter++` is really **3 steps** (read, add, write), so a switch in the
middle loses updates.

``` c
/* ❌ BAD (both FreeRTOS and Zephyr): two tasks do this */
counter++;
```

``` c
/* ✅ FreeRTOS fix */
taskENTER_CRITICAL(); counter++; taskEXIT_CRITICAL();
/* or protect with a mutex */
```

``` c
/* ✅ Zephyr fix: atomic operations */
atomic_t counter = ATOMIC_INIT(0);
atomic_inc(&counter);
atomic_val_t v = atomic_get(&counter);
/* or protect with k_mutex */
```

------------------------------------------------------------------------

## 30. Deadlocks

Two tasks wait for each other **forever**.

    Task A holds Mutex1, wants Mutex2
    Task B holds Mutex2, wants Mutex1   -->  both stuck forever

**Fixes:** (1) always lock in the **same order**, (2) use **timeouts**,
(3) hold locks briefly.

``` c
/* FreeRTOS: timeout prevents permanent block */
if (xSemaphoreTake(m1, pdMS_TO_TICKS(100)) == pdTRUE) {
    if (xSemaphoreTake(m2, pdMS_TO_TICKS(100)) == pdTRUE) {
        /* work */
        xSemaphoreGive(m2);
    }
    xSemaphoreGive(m1);
}
```

``` c
/* Zephyr */
if (k_mutex_lock(&m1, K_MSEC(100)) == 0) {
    if (k_mutex_lock(&m2, K_MSEC(100)) == 0) {
        /* work */
        k_mutex_unlock(&m2);
    }
    k_mutex_unlock(&m1);
}
```

------------------------------------------------------------------------

## 31. Priority Inversion

A **high**-priority task waits for a resource held by a **low**-priority
task, while a **medium** task keeps running and starves the low one. So
the high task is effectively blocked by the medium one.

    High:   ---- wants mutex (blocked) ----------------> late!
    Medium: ======== running the whole time =============
    Low:    --holds mutex--(can't run, Medium has CPU)

Fix: use a **mutex** (not a binary semaphore). Both RTOSes then apply
priority inheritance (next topic).

------------------------------------------------------------------------

## 32. Priority Inheritance

The mutex holder **temporarily gets the priority of the highest
waiter**, so it finishes quickly and releases the lock.

``` c
/* FreeRTOS: mutexes do it automatically. Binary semaphores do NOT. */
SemaphoreHandle_t xM = xSemaphoreCreateMutex();      /* ✅ has inheritance */
SemaphoreHandle_t xB = xSemaphoreCreateBinary();     /* ❌ no inheritance  */
```

``` c
/* Zephyr: k_mutex does it automatically. k_sem does NOT. */
K_MUTEX_DEFINE(m);                                    /* ✅ has inheritance */
K_SEM_DEFINE(s, 1, 1);                                /* ❌ no inheritance  */
```

------------------------------------------------------------------------

## 33. Starvation

A task **never gets CPU time** because higher-priority tasks always run.

``` c
/* ❌ BAD: high-priority task never blocks, so everything below it starves */
void vHog(void *pv) { for (;;) { crunch_numbers(); } }

/* ✅ GOOD: let lower tasks run */
void vFair(void *pv) { for (;;) { crunch_numbers(); vTaskDelay(1); } }
```

``` c
/* Zephyr: same idea */
void fair(void *a, void *b, void *c) { while (1) { crunch_numbers(); k_msleep(1); } }
```

> 💡 Rule: **every task should block somewhere** (delay, semaphore,
> queue).

------------------------------------------------------------------------

## 34. Watchdog Timer

A hardware timer that **resets the MCU** if your code stops "feeding"
it. This catches hangs and deadlocks.

``` c
/* FreeRTOS: no built-in watchdog; use your MCU's. Example: STM32 HAL */
extern IWDG_HandleTypeDef hiwdg;

void vWatchdogTask(void *pv) {
    for (;;) {
        if (all_tasks_alive()) { HAL_IWDG_Refresh(&hiwdg); }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
```

``` c
/* Zephyr (CONFIG_WATCHDOG=y) */
#include <zephyr/drivers/watchdog.h>

const struct device *wdt = DEVICE_DT_GET(DT_ALIAS(watchdog0));

struct wdt_timeout_cfg cfg = {
    .window.min = 0,
    .window.max = 2000,                  /* ms */
    .callback   = NULL,
    .flags      = WDT_FLAG_RESET_SOC,
};
int ch = wdt_install_timeout(wdt, &cfg);
wdt_setup(wdt, WDT_OPT_PAUSE_HALTED_BY_DBG);

while (1) {
    wdt_feed(wdt, ch);                   /* "I'm alive!" */
    k_msleep(500);
}
```

------------------------------------------------------------------------

## 35. Memory Management

Embedded rule of thumb: **avoid unplanned allocation**. Know where every
byte lives.

  Memory         FreeRTOS                 Zephyr
  -------------- ------------------------ ----------------------
  Task stack     Per task (words)         Per thread (bytes)
  Heap           `heap_1` ... `heap_5`    `k_heap`, `k_malloc`
  Fixed blocks   n/a (use queues/pools)   `k_mem_slab`

``` c
/* Zephyr memory slab: fixed-size blocks, no fragmentation */
K_MEM_SLAB_DEFINE(my_slab, 64, 8, 4);     /* block size, count, align */

void *block;
if (k_mem_slab_alloc(&my_slab, &block, K_NO_WAIT) == 0) {
    /* use block */
    k_mem_slab_free(&my_slab, block);
}
```

------------------------------------------------------------------------

## 36. Stack Management

Each task has its **own stack** for local variables and function calls.
Too small leads to a crash.

``` c
/* FreeRTOS: size is in WORDS (4 bytes on Cortex-M), so 256 = 1 KB */
xTaskCreate(vTask, "T", 256, NULL, 1, NULL);

/* How much stack was never used? (smaller = closer to overflow) */
UBaseType_t spare = uxTaskGetStackHighWaterMark(NULL);

/* FreeRTOSConfig.h: catch overflows */
#define configCHECK_FOR_STACK_OVERFLOW 2
void vApplicationStackOverflowHook(TaskHandle_t t, char *name) { for(;;); }
```

``` c
/* Zephyr: size in BYTES */
K_THREAD_STACK_DEFINE(stack, 1024);

/* prj.conf: CONFIG_THREAD_STACK_INFO=y  CONFIG_INIT_STACKS=y */
size_t unused;
k_thread_stack_space_get(&my_thread_data, &unused);
printk("unused stack: %u bytes\n", (unsigned)unused);

/* prj.conf: CONFIG_STACK_SENTINEL=y   (detects overflow) */
```

------------------------------------------------------------------------

## 37. Heap Management

The **heap** is memory you request at run time.

``` c
/* FreeRTOS: FreeRTOSConfig.h */
#define configTOTAL_HEAP_SIZE   (20 * 1024)

void *p = pvPortMalloc(100);
vPortFree(p);
size_t freeNow = xPortGetFreeHeapSize();
size_t minEver = xPortGetMinimumEverFreeHeapSize();
```

    # Zephyr: prj.conf
    CONFIG_HEAP_MEM_POOL_SIZE=4096

``` c
void *p = k_malloc(100);
k_free(p);

/* Your own private heap */
K_HEAP_DEFINE(my_heap, 1024);
void *q = k_heap_alloc(&my_heap, 64, K_NO_WAIT);
k_heap_free(&my_heap, q);
```

> FreeRTOS heap choices: `heap_1` (never frees), `heap_2` (simple),
> **`heap_4`** (best general, merges free blocks), `heap_5` (multiple
> RAM regions).

------------------------------------------------------------------------

## 38. Static Memory Allocation

You provide **all memory at compile time**, so there is no heap and no
surprise failures. Preferred for safety-critical code.

``` c
/* FreeRTOS: FreeRTOSConfig.h -> configSUPPORT_STATIC_ALLOCATION 1 */
static StaticTask_t xTaskBuf;
static StackType_t  xStack[256];

TaskHandle_t h = xTaskCreateStatic(vTask, "T", 256, NULL, 1, xStack, &xTaskBuf);

static StaticSemaphore_t xSemBuf;
SemaphoreHandle_t s = xSemaphoreCreateBinaryStatic(&xSemBuf);

/* You must also supply vApplicationGetIdleTaskMemory() */
```

``` c
/* Zephyr: static by design */
K_THREAD_STACK_DEFINE(stack, 1024);
static struct k_thread thread_data;
K_SEM_DEFINE(sem, 0, 1);
K_MSGQ_DEFINE(q, sizeof(int), 8, 4);
```

------------------------------------------------------------------------

## 39. Dynamic Memory Allocation

Kernel objects are created **at run time** from the heap (simpler, but
can fail if heap is exhausted).

``` c
/* FreeRTOS: configSUPPORT_DYNAMIC_ALLOCATION 1 */
TaskHandle_t h;
if (xTaskCreate(vTask, "T", 256, NULL, 1, &h) != pdPASS) {
    /* out of heap! handle the error */
}
QueueHandle_t q = xQueueCreate(8, sizeof(int));
if (q == NULL) { /* out of heap */ }
```

``` c
/* Zephyr */
int *arr = k_malloc(10 * sizeof(int));
if (arr == NULL) { /* out of heap */ }
k_free(arr);
```

> ✅ Good habit: allocate everything once at **startup**, never in the
> main loop.

------------------------------------------------------------------------

## 40. Task Notifications

A **built-in lightweight signal** inside every FreeRTOS task. It is
faster and uses less RAM than a semaphore or queue.

``` c
/* FreeRTOS: act like a binary/counting semaphore */
void vWorker(void *pv) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);   /* wait for a notification */
        do_work();
    }
}
/* from another task */  xTaskNotifyGive(hWorker);
/* from an ISR       */  vTaskNotifyGiveFromISR(hWorker, &woken);

/* Send a 32-bit value / flags */
xTaskNotify(hWorker, 0x01, eSetBits);
uint32_t val;
xTaskNotifyWait(0, 0xFFFFFFFF, &val, portMAX_DELAY);
```

``` c
/* Zephyr: no per-thread notification. Closest equivalents: */
K_SEM_DEFINE(wake, 0, 1);       /* simple signal */
k_sem_give(&wake);
k_sem_take(&wake, K_FOREVER);

K_EVENT_DEFINE(flags);          /* flags/bits */
k_event_post(&flags, BIT(0));
```

------------------------------------------------------------------------

## 41. Multi-Core Scheduling

With 2+ CPU cores, tasks can run **truly in parallel**. You can also
**pin** a task to a core.

``` c
/* FreeRTOS on ESP32 (ESP-IDF): pin to core 0 or 1 */
xTaskCreatePinnedToCore(vTask, "T", 2048, NULL, 1, &h, 1);   /* core 1 */

/* FreeRTOS SMP kernel (v11+) FreeRTOSConfig.h */
#define configNUMBER_OF_CORES    2
#define configUSE_CORE_AFFINITY  1
vTaskCoreAffinitySet(h, (1 << 0));   /* run on core 0 only */
```

    # Zephyr: prj.conf
    CONFIG_SMP=y
    CONFIG_MP_MAX_NUM_CPUS=2
    CONFIG_SCHED_CPU_MASK=y

``` c
/* Create thread stopped, set CPU mask, then start */
k_thread_create(&t, stack, K_THREAD_STACK_SIZEOF(stack), fn, NULL, NULL, NULL, 5, 0, K_FOREVER);
k_thread_cpu_mask_clear(&t);
k_thread_cpu_mask_enable(&t, 1);     /* allow CPU 1 only */
k_thread_start(&t);
```

> ⚠️ With multiple cores, shared data needs mutexes/atomics even more.

------------------------------------------------------------------------

## 42. Idle Task

When nothing else is ready, the RTOS runs the **idle task/thread**. It's
a good place to sleep the CPU.

``` c
/* FreeRTOS: created automatically at priority 0.
   FreeRTOSConfig.h: configUSE_IDLE_HOOK 1  */
void vApplicationIdleHook(void) {
    __WFI();                         /* sleep until next interrupt */
}
```

``` c
/* Zephyr: idle thread is automatic and already sleeps the CPU.
   With CONFIG_PM=y it enters low-power states by itself. */
k_cpu_idle();                        /* manually: sleep until interrupt */
```

> 💡 Never block inside the FreeRTOS idle hook.

------------------------------------------------------------------------

## 43. Tickless Idle

Normally the tick fires every 1 ms, even when idle, which wastes power.
**Tickless** stops the tick and sleeps until the next real event.

``` c
/* FreeRTOSConfig.h */
#define configUSE_TICKLESS_IDLE                1
#define configEXPECTED_IDLE_TIME_BEFORE_SLEEP  5   /* ticks */
/* Port-specific: portSUPPRESS_TICKS_AND_SLEEP() (many Cortex-M ports provide it) */
```

    # Zephyr: prj.conf (usually default on modern boards)
    CONFIG_TICKLESS_KERNEL=y

------------------------------------------------------------------------

## 44. Power Management

Save power by sleeping when idle, and shutting off unused peripherals.

``` c
/* FreeRTOS: tickless idle + MCU sleep */
void vApplicationIdleHook(void) {
    HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
}
```

    # Zephyr: prj.conf
    CONFIG_PM=y
    CONFIG_PM_DEVICE=y

``` c
#include <zephyr/pm/policy.h>
#include <zephyr/pm/device.h>

/* Forbid a deep sleep state while you need fast response */
pm_policy_state_lock_get(PM_STATE_SUSPEND_TO_IDLE, PM_ALL_SUBSTATES);
/* ... time-critical work ... */
pm_policy_state_lock_put(PM_STATE_SUSPEND_TO_IDLE, PM_ALL_SUBSTATES);

/* Suspend / resume a device (e.g. a sensor) */
pm_device_action_run(dev, PM_DEVICE_ACTION_SUSPEND);
pm_device_action_run(dev, PM_DEVICE_ACTION_RESUME);
```

------------------------------------------------------------------------

## 45. RTOS Configuration

**FreeRTOS** = edit `FreeRTOSConfig.h`. **Zephyr** = edit `prj.conf`.

``` c
/* FreeRTOSConfig.h: common settings */
#define configUSE_PREEMPTION               1
#define configCPU_CLOCK_HZ                 (SystemCoreClock)
#define configTICK_RATE_HZ                 1000
#define configMAX_PRIORITIES               5
#define configMINIMAL_STACK_SIZE           128
#define configTOTAL_HEAP_SIZE              (16 * 1024)
#define configUSE_MUTEXES                  1
#define configUSE_RECURSIVE_MUTEXES        1
#define configUSE_COUNTING_SEMAPHORES      1
#define configUSE_TIMERS                   1
#define configCHECK_FOR_STACK_OVERFLOW     2
#define configSUPPORT_STATIC_ALLOCATION    0
#define configSUPPORT_DYNAMIC_ALLOCATION   1
```

    # Zephyr prj.conf: common settings
    CONFIG_MAIN_STACK_SIZE=2048
    CONFIG_HEAP_MEM_POOL_SIZE=4096
    CONFIG_SYS_CLOCK_TICKS_PER_SEC=1000
    CONFIG_NUM_PREEMPT_PRIORITIES=15
    CONFIG_THREAD_NAME=y
    CONFIG_THREAD_STACK_INFO=y
    CONFIG_THREAD_MONITOR=y
    CONFIG_PRINTK=y
    CONFIG_ASSERT=y

------------------------------------------------------------------------

## 46. Real-Time Constraints

  Type       Missing a deadline means...              Example
  ---------- ---------------------------------------- -----------------------
  **Hard**   System failure                           Airbag, motor control
  **Firm**   Result is useless, but system survives   Video frame
  **Soft**   Quality drops                            UI update

Check if a job meets its deadline:

``` c
/* FreeRTOS */
TickType_t start = xTaskGetTickCount();
do_control_loop();
TickType_t used = xTaskGetTickCount() - start;
if (used > pdMS_TO_TICKS(5)) { /* deadline (5 ms) missed! */ }
```

``` c
/* Zephyr */
uint32_t start = k_cycle_get_32();
do_control_loop();
uint32_t us = k_cyc_to_us_floor32(k_cycle_get_32() - start);
if (us > 5000) { /* deadline (5 ms) missed! */ }
```

------------------------------------------------------------------------

## 47. Deterministic Execution

**Deterministic** = same input leads to the same timing every time.
Achieve it with fixed priorities, periodic scheduling, no unbounded
loops, and no malloc in time-critical paths.

``` c
/* FreeRTOS: exactly every 10 ms */
void vControl(void *pv) {
    TickType_t last = xTaskGetTickCount();
    for (;;) {
        control_step();
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
    }
}
```

``` c
/* Zephyr: exactly every 10 ms */
void control(void *a, void *b, void *c) {
    int64_t next = k_uptime_get();
    while (1) {
        control_step();
        next += 10;
        k_sleep(K_TIMEOUT_ABS_MS(next));
    }
}
```

------------------------------------------------------------------------

## 48. Worst-Case Execution Time (WCET)

**WCET** = the longest a piece of code can take. Measure it many times
and keep the **maximum**, then leave a safety margin.

``` c
/* FreeRTOS on Cortex-M: DWT cycle counter */
static void cyccnt_init(void) {
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t worst = 0;
uint32_t t0 = DWT->CYCCNT;
my_function();
uint32_t dt = DWT->CYCCNT - t0;
if (dt > worst) worst = dt;          /* cycles; divide by CPU MHz for us */
```

``` c
/* Zephyr: portable */
static uint32_t worst_us;

uint32_t t0 = k_cycle_get_32();
my_function();
uint32_t us = k_cyc_to_us_ceil32(k_cycle_get_32() - t0);
if (us > worst_us) worst_us = us;
printk("WCET so far: %u us\n", worst_us);
```

------------------------------------------------------------------------

## 49. Latency

**Latency** = delay between an event and the response. - **Interrupt
latency**: event → ISR starts - **Scheduling latency**: ISR gives
semaphore → task actually runs

``` c
/* FreeRTOS: measure ISR-to-task latency */
volatile uint32_t t_isr;

void HAL_GPIO_EXTI_Callback(uint16_t pin) {
    t_isr = DWT->CYCCNT;                         /* timestamp in ISR */
    BaseType_t w = pdFALSE;
    xSemaphoreGiveFromISR(xSignal, &w);
    portYIELD_FROM_ISR(w);
}
void vHandler(void *pv) {
    for (;;) {
        xSemaphoreTake(xSignal, portMAX_DELAY);
        uint32_t latency = DWT->CYCCNT - t_isr;  /* cycles */
    }
}
```

``` c
/* Zephyr */
static volatile uint32_t t_isr;

void btn_isr(const struct device *d, struct gpio_callback *cb, uint32_t pins) {
    t_isr = k_cycle_get_32();
    k_sem_give(&signal_sem);
}
void handler(void *a, void *b, void *c) {
    while (1) {
        k_sem_take(&signal_sem, K_FOREVER);
        uint32_t us = k_cyc_to_us_floor32(k_cycle_get_32() - t_isr);
        printk("latency: %u us\n", us);
    }
}
```

> To cut latency: raise the handler's priority, shorten ISRs, avoid long
> critical sections.

------------------------------------------------------------------------

## 50. Jitter

**Jitter** = variation in timing. A task meant to run every 10 ms that
actually runs at 10.0, 10.3, 9.8, 10.5 ms has jitter.

``` c
/* FreeRTOS: measure period jitter with the cycle counter */
uint32_t prev = DWT->CYCCNT;
for (;;) {
    vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
    uint32_t now = DWT->CYCCNT;
    uint32_t period = now - prev;        /* ideal = 10 ms worth of cycles */
    prev = now;
    /* jitter = |period - ideal| ; track the max */
}
```

``` c
/* Zephyr */
int64_t next = k_uptime_get();
uint32_t prev = k_cycle_get_32();
int32_t max_jitter_us = 0;

while (1) {
    next += 10;
    k_sleep(K_TIMEOUT_ABS_MS(next));

    uint32_t now = k_cycle_get_32();
    int32_t period_us = (int32_t)k_cyc_to_us_floor32(now - prev);
    prev = now;

    int32_t jitter = abs(period_us - 10000);
    if (jitter > max_jitter_us) max_jitter_us = jitter;
}
```

> To reduce jitter: higher priority for the timing task, short
> ISRs/critical sections, no heavy work or `printf` inside the loop.

------------------------------------------------------------------------

## Appendix: Quick cheat sheet

  -----------------------------------------------------------------------------------------
  Action                  FreeRTOS                          Zephyr
  ----------------------- --------------------------------- -------------------------------
  Create task/thread      `xTaskCreate()`                   `K_THREAD_DEFINE` /
                                                            `k_thread_create()`

  Sleep                   `vTaskDelay(pdMS_TO_TICKS(ms))`   `k_msleep(ms)`

  Periodic                `vTaskDelayUntil()`               `k_sleep(K_TIMEOUT_ABS_MS())`

  Yield                   `taskYIELD()`                     `k_yield()`

  Suspend / resume        `vTaskSuspend/Resume`             `k_thread_suspend/resume`

  Binary semaphore        `xSemaphoreCreateBinary`          `K_SEM_DEFINE(s,0,1)`

  Counting semaphore      `xSemaphoreCreateCounting`        `K_SEM_DEFINE(s,0,N)`

  Mutex                   `xSemaphoreCreateMutex`           `K_MUTEX_DEFINE`

  Queue                   `xQueueCreate`                    `K_MSGQ_DEFINE` /
                                                            `K_FIFO_DEFINE`

  Event flags             `xEventGroupCreate`               `K_EVENT_DEFINE`

  Timer                   `xTimerCreate`                    `K_TIMER_DEFINE`

  ISR-safe give           `xSemaphoreGiveFromISR`           `k_sem_give`

  Critical section        `taskENTER_CRITICAL()`            `irq_lock()`

  Malloc                  `pvPortMalloc`                    `k_malloc`

  Stack watermark         `uxTaskGetStackHighWaterMark`     `k_thread_stack_space_get`

  Time                    `xTaskGetTickCount()`             `k_uptime_get()`

  Config file             `FreeRTOSConfig.h`                `prj.conf`
  -----------------------------------------------------------------------------------------

### Golden rules

1.  Every task should **block** somewhere.
2.  Keep ISRs **tiny**; defer work to a task.
3.  Use **mutexes** for shared resources, **semaphores** for signaling.
4.  Always use **timeouts** instead of waiting forever when possible.
5.  Check **stack usage** and **heap usage** early.
6.  Remember the priority direction: **FreeRTOS high = important, Zephyr
    low = important**.

------------------------------------------------------------------------

## 🧪 How to turn these notes into practical labs

> \[!example\] Suggested practice sequence 1. **Scheduling:** create two
> tasks/threads that blink LEDs at different rates. 2.
> **Synchronization:** use a binary semaphore to signal a button press
> to a worker task. 3. **Data transfer:** send sensor readings through a
> queue/message queue. 4. **Resource protection:** share a UART or I²C
> peripheral behind a mutex. 5. **Interrupt handling:** wake a task from
> a GPIO interrupt, then process the event outside the ISR. 6. **Fault
> handling:** deliberately create a stack problem or blocked-task
> scenario in a safe test project, then inspect the result. 7.
> **Timing:** measure periodic-task jitter and execution time with a
> hardware timer or cycle counter.

> \[!warning\] Before copying code into a project These snippets are
> teaching examples, not drop-in projects. Check the target's interrupt
> rules, available kernel options, stack sizes, board configuration, and
> RTOS version. In particular, verify ISR-safe APIs and configuration
> symbols against the version you are building.

> \[!tip\] Obsidian workflow - Add a `[[Project name]]` link beside each
> concept when you implement it. - Use task notes such as
> `[[Lab - Binary Semaphore]]` and `[[Lab - Message Queue]]` to keep
> experiments separate from this reference. - Add a `#tested` tag only
> after compiling and running an example on hardware. - Use backlinks to
> connect this handbook to your board notes, driver notes, and project
> logs.

## 🔗 Related notes to create

-   \[\[RTOS - Task Scheduling\]\]
-   \[\[RTOS - Synchronization\]\]
-   \[\[RTOS - Semaphores and Mutexes\]\]
-   \[\[RTOS - Queues and Message Passing\]\]
-   \[\[RTOS - Interrupts and Deferred Work\]\]
-   \[\[RTOS - Memory and Stack Management\]\]
-   \[\[RTOS - Timing and Determinism\]\]
-   \[\[FreeRTOS - API Quick Reference\]\]
-   \[\[Zephyr - Kernel API Quick Reference\]\]

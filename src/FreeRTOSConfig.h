#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#define INCLUDE_vTaskDelay                      1

#define configUSE_TICK_HOOK                     0
#define configUSE_PASSIVE_IDLE_HOOK             0
#define configUSE_PREEMPTION                    1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configUSE_TICKLESS_IDLE                 0
#define configCPU_CLOCK_HZ                      133000000 // Frequencia padrão da Pico
#define configTICK_RATE_HZ                      ((TickType_t)1000)
#define configMAX_PRIORITIES                    5
#define configMINIMAL_STACK_SIZE                128
#define configMAX_TASK_NAME_LEN                 16
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_TASK_NOTIFICATIONS            1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   3
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configQUEUE_REGISTRY_SIZE               10
#define configUSE_QUEUE_SETS                    0
#define configUSE_TIME_SLICING                  1
#define configUSE_NEWLIB_REENTRANT              0
#define configENABLE_BACKWARD_COMPATIBILITY     0
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS 5

/* Stack e Heap */
#define configSTACK_DEPTH_TYPE                  uint32_t
#define configSUPPORT_STATIC_ALLOCATION         1
#define configSUPPORT_DYNAMIC_ALLOCATION        1
#define configTOTAL_HEAP_SIZE                   (128 * 1024)
#define configAPPLICATION_ALLOCATED_HEAP        0

/* Hook functions */
#define configCHECK_FOR_STACK_OVERFLOW          2
#define configUSE_MALLOC_FAILED_HOOK            1
#define configUSE_IDLE_HOOK                     0

/* Software Timer definitions. */
#define configUSE_TIMERS                        1
#define configTIMER_TASK_PRIORITY               (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            1024

/* SMP (Multicore) definitions - Específico RP2040 */
#define configNUMBER_OF_CORES                   2
#define configTICK_CORE                         0
#define configRUN_MULTIPLE_PRIORITIES           1

/* Mapeamento de interrupções para o port do RP2040 */
#define vPortSVCHandler         ISR_svcall
#define xPortPendSVHandler      ISR_pendsv
#define xPortSysTickHandler     ISR_systick

/* Spinlock IDs reservados para o FreeRTOS */
#ifndef configSMP_SPINLOCK_0
    #define configSMP_SPINLOCK_0 16
#endif
#ifndef configSMP_SPINLOCK_1
    #define configSMP_SPINLOCK_1 17
#endif

#endif /* FREERTOS_CONFIG_H */
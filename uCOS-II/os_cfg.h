#ifndef OS_CFG_H
#define OS_CFG_H

/* ---------------------- MISCELLANEOUS ----------------------- */
#define OS_APP_HOOKS_EN           0u    /* Application-defined hooks disabled       */
#define OS_ARG_CHK_EN             1u    /* Enable argument checking for student labs*/
#define OS_CPU_HOOKS_EN           1u    /* uC/OS-II hooks enabled                   */

#define OS_DEBUG_EN               0u    /* Disable extra debug ROM constants        */

#define OS_EVENT_MULTI_EN         0u    /* Disable multi-pend to save RAM/ROM       */
#define OS_EVENT_NAME_EN          0u    /* Disable event names to save RAM          */

#define OS_LOWEST_PRIO           15u    /* Lowest priority (0 = highest, 15 = idle) */
#define OS_MAX_EVENTS            10u    /* Max semaphores/queues/mutexes in system  */
#define OS_MAX_FLAGS              2u    /* Max event flag groups                    */
#define OS_MAX_MEM_PART           2u    /* Max memory partitions                    */
#define OS_MAX_QS                 4u    /* Max message queues                       */
#define OS_MAX_TASKS              8u    /* Max user tasks (keeps TCB RAM low)       */

#define OS_SCHED_LOCK_EN          1u    /* Include OSSchedLock() / OSSchedUnlock()  */
#define OS_TICK_STEP_EN           0u    /* Disable uC/OS-View tick stepping         */
#define OS_TICKS_PER_SEC        100u    /* 100 Hz system tick = 10 ms resolution    */

/* --------------------- TASK STACK SIZES --------------------- */
#define OS_TASK_TMR_STK_SIZE    128u    /* Timer task stack size (in OS_STK words)  */
#define OS_TASK_STAT_STK_SIZE   128u    /* Statistics task stack size               */
#define OS_TASK_IDLE_STK_SIZE   128u    /* Idle task stack size (256 bytes)         */

/* --------------------- TASK MANAGEMENT ---------------------- */
#define OS_TASK_CHANGE_PRIO_EN    1u    /* Include OSTaskChangePrio()               */
#define OS_TASK_CREATE_EN         1u    /* Include OSTaskCreate()                   */
#define OS_TASK_CREATE_EXT_EN     0u    /* Disable extended create to save RAM      */
#define OS_TASK_DEL_EN            1u    /* Include OSTaskDel()                      */
#define OS_TASK_NAME_EN           0u    /* Disable task names to save RAM           */
#define OS_TASK_PROFILE_EN        0u    /* Disable profiling variables              */
#define OS_TASK_QUERY_EN          1u    /* Include OSTaskQuery()                    */
#define OS_TASK_REG_TBL_SIZE      0u    /* Disable task registers                   */
#define OS_TASK_STAT_EN           0u    /* Disable statistics task (saves 1 task)   */
#define OS_TASK_STAT_STK_CHK_EN   0u    /* Disable stack checking                   */
#define OS_TASK_SUSPEND_EN        1u    /* Include OSTaskSuspend() / Resume()       */
#define OS_TASK_SW_HOOK_EN        1u    /* Include OSTaskSwHook()                   */

/* ----------------------- EVENT FLAGS ------------------------ */
#define OS_FLAG_EN                1u    /* Enable event flags                       */
#define OS_FLAG_ACCEPT_EN         1u
#define OS_FLAG_DEL_EN            0u
#define OS_FLAG_GRP_PU_EN         0u
#define OS_FLAG_NAME_EN           0u
#define OS_FLAG_QUERY_EN          0u
#define OS_FLAG_WAIT_CLR_EN       1u
#define OS_FLAGS_NBITS           16u    /* 16-bit flags suit 16-bit MSP430 CPU      */

/* -------------------- MESSAGE MAILBOXES --------------------- */
#define OS_MBOX_EN                1u    /* Enable mailboxes                         */
#define OS_MBOX_ACCEPT_EN         1u
#define OS_MBOX_DEL_EN            0u
#define OS_MBOX_PEND_ABORT_EN     0u
#define OS_MBOX_POST_EN           1u
#define OS_MBOX_POST_OPT_EN       0u
#define OS_MBOX_QUERY_EN          0u

/* --------------------- MEMORY MANAGEMENT -------------------- */
#define OS_MEM_EN                 0u    /* Disable dynamic partitions for simplicity*/
#define OS_MEM_NAME_EN            0u
#define OS_MEM_QUERY_EN           0u

/* ---------------- MUTUAL EXCLUSION SEMAPHORES --------------- */
#define OS_MUTEX_EN               1u    /* Enable Mutexes (for Lab 3)               */
#define OS_MUTEX_ACCEPT_EN        1u
#define OS_MUTEX_DEL_EN           0u
#define OS_MUTEX_QUERY_EN         0u

/* ---------------------- MESSAGE QUEUES ---------------------- */
#define OS_Q_EN                   1u    /* Enable Message Queues (for Lab 4)        */
#define OS_Q_ACCEPT_EN            1u
#define OS_Q_DEL_EN               0u
#define OS_Q_FLUSH_EN             1u
#define OS_Q_PEND_ABORT_EN        0u
#define OS_Q_POST_EN              1u
#define OS_Q_POST_FRONT_EN        0u
#define OS_Q_POST_OPT_EN          0u
#define OS_Q_QUERY_EN             0u

/* ------------------------ SEMAPHORES ------------------------ */
#define OS_SEM_EN                 1u    /* Enable Semaphores (for Lab 2)            */
#define OS_SEM_ACCEPT_EN          1u
#define OS_SEM_DEL_EN             0u
#define OS_SEM_PEND_ABORT_EN      0u
#define OS_SEM_QUERY_EN           0u
#define OS_SEM_SET_EN             1u

/* --------------------- TIME MANAGEMENT ---------------------- */
#define OS_TIME_DLY_HMSM_EN       1u    /* Include OSTimeDlyHMSM()                  */
#define OS_TIME_DLY_RESUME_EN     1u    /* Include OSTimeDlyResume()                */
#define OS_TIME_GET_SET_EN        1u    /* Include OSTimeGet() and OSTimeSet()      */
#define OS_TIME_TICK_HOOK_EN      1u    /* Include OSTimeTickHook()                 */

/* --------------------- TIMER MANAGEMENT --------------------- */
#define OS_TMR_EN                 0u    /* Disable software timers to save 1 task   */
#define OS_TMR_CFG_MAX            4u
#define OS_TMR_CFG_NAME_EN        0u
#define OS_TMR_CFG_WHEEL_SIZE     4u
#define OS_TMR_CFG_TICKS_PER_SEC 10u

#endif

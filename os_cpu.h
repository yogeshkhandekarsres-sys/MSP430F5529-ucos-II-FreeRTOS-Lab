#ifndef OS_CPU_H
#define OS_CPU_H

#ifdef  OS_CPU_GLOBALS
#define OS_CPU_EXT
#else
#define OS_CPU_EXT  extern
#endif

/* ---------------------- DATA TYPES ------------------------ */
typedef unsigned char  BOOLEAN;
typedef unsigned char  INT8U;
typedef signed   char  INT8S;
typedef unsigned int   INT16U;
typedef signed   int   INT16S;
typedef unsigned long  INT32U;
typedef signed   long  INT32S;
typedef float          FP32;
typedef double         FP64;

typedef unsigned int   OS_STK;      /* Each stack entry is 16-bit wide */
typedef unsigned int   OS_CPU_SR;   /* Status Register (SR) is 16-bit  */

/* ------------------- CRITICAL SECTIONS -------------------- */
/* Method #3: Save Status Register (SR) in local variable and disable interrupts */
#define OS_CRITICAL_METHOD   3u

#if OS_CRITICAL_METHOD == 3u
#define OS_ENTER_CRITICAL()  do { cpu_sr = OS_CPU_SR_Save(); } while (0)
#define OS_EXIT_CRITICAL()   do { OS_CPU_SR_Restore(cpu_sr); } while (0)
#endif

/* ---------------------- MSP430X MISC ---------------------- */
#define OS_STK_GROWTH        1u     /* Stack grows from HIGH to LOW memory */

#define OS_TASK_SW()         OSCtxSw()

/* ----------------------- PROTOTYPES ----------------------- */
#if OS_CRITICAL_METHOD == 3u
OS_CPU_SR  OS_CPU_SR_Save(void);
void       OS_CPU_SR_Restore(OS_CPU_SR cpu_sr);
#endif

void       OSCtxSw(void);
void       OSIntCtxSw(void);
void       OSStartHighRdy(void);

#endif

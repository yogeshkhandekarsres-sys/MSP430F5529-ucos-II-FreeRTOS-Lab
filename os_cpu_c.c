#define  OS_CPU_GLOBALS
#include "ucos_ii.h"

/* --------------- TASK STACK INITIALIZATION ---------------- */
/* Initializes stack frame for MSP430X Large Code Model (20-bit PC, 16-bit data) */
OS_STK *OSTaskStkInit(void (*task)(void *p_arg),
                      void *p_arg,
                      OS_STK *ptos,
                      INT16U opt)
{
    OS_STK *stk;
    INT32U  pc;

    (void)opt;

    stk    = ptos;
    pc     = (INT32U)task;

    /* MSP430X stores 20-bit return address + upper 4 bits combined with SR:
     * Word 1 (higher addr): Lower 16 bits of PC
     * Word 2 (lower addr) : Upper 4 bits of PC in bits 15..12 + SR (GIE=1 -> 0x0008) */
    *stk-- = (OS_STK)(pc & 0xFFFFu);
    *stk-- = (OS_STK)(((pc >> 4) & 0xF000u) | 0x0008u);

    /* General purpose registers R15 down to R4 (16-bit data model) */
    *stk-- = (OS_STK)0x1515u;          /* R15 */
    *stk-- = (OS_STK)0x1414u;          /* R14 */
    *stk-- = (OS_STK)0x1313u;          /* R13 */
    *stk-- = (OS_STK)0x1212u;          /* R12 (p_arg passed in R12 by TI ABI) */
    *stk   = (OS_STK)p_arg;
    stk--;
    *stk-- = (OS_STK)0x1111u;          /* R11 */
    *stk-- = (OS_STK)0x1010u;          /* R10 */
    *stk-- = (OS_STK)0x0909u;          /* R9  */
    *stk-- = (OS_STK)0x0808u;          /* R8  */
    *stk-- = (OS_STK)0x0707u;          /* R7  */
    *stk-- = (OS_STK)0x0606u;          /* R6  */
    *stk-- = (OS_STK)0x0505u;          /* R5  */
    *stk   = (OS_STK)0x0404u;          /* R4  */

    return (stk);
}

/* -------------------- REQUIRED OS HOOKS ------------------- */
#if OS_CPU_HOOKS_EN > 0u
void OSInitHookBegin(void) {}
void OSInitHookEnd(void) {}
void OSTaskCreateHook(OS_TCB *ptcb) { (void)ptcb; }
void OSTaskDelHook(OS_TCB *ptcb)    { (void)ptcb; }
void OSTaskIdleHook(void)           { __bis_SR_register(LPM0_bits | GIE); }
void OSTaskReturnHook(OS_TCB *ptcb) { (void)ptcb; }
void OSTaskStatHook(void)           {}
void OSTaskSwHook(void)             {}
void OSTCBInitHook(OS_TCB *ptcb)    { (void)ptcb; }
void OSTimeTickHook(void)           {}
#endif

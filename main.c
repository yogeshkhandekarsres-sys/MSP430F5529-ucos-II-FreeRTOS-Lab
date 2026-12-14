#include <msp430.h>
#include "ucos_ii.h"

/* ---------------- TASK STACKS & PRIORITIES ---------------- */
#define TASK_STACK_SIZE     128u    /* 128 words = 256 bytes per task */

#define TASK_RED_LED_PRIO     5u    /* Higher priority task           */
#define TASK_GREEN_LED_PRIO   6u    /* Lower priority task            */

static OS_STK TaskRedLedStk[TASK_STACK_SIZE];
static OS_STK TaskGreenLedStk[TASK_STACK_SIZE];

/* ------------------ FUNCTION PROTOTYPES ------------------- */
static void Hardware_Init(void);
static void TimerA0_TickInit(void);
static void Task_RedLED(void *p_arg);
static void Task_GreenLED(void *p_arg);

/* ------------------------- MAIN --------------------------- */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;       /* Stop watchdog timer            */

    Hardware_Init();                /* Configure LEDs and pins        */

    OSInit();                       /* Initialize uC/OS-II kernel     */

    /* Create Task 1: Blink Red LED (P1.0) */
    OSTaskCreate(Task_RedLED,
                 (void *)0,
                 &TaskRedLedStk[TASK_STACK_SIZE - 1u],
                 TASK_RED_LED_PRIO);

    /* Create Task 2: Blink Green LED (P4.7) */
    OSTaskCreate(Task_GreenLED,
                 (void *)0,
                 &TaskGreenLedStk[TASK_STACK_SIZE - 1u],
                 TASK_GREEN_LED_PRIO);

    TimerA0_TickInit();             /* Start 10 ms RTOS system tick   */

    OSStart();                      /* Start multitasking (never returns) */

    return 0;
}

/* --------------------- HARDWARE SETUP --------------------- */
static void Hardware_Init(void)
{
    /* Configure P1.0 (Red LED) and P4.7 (Green LED) as outputs */
    P1DIR |= BIT0;
    P1OUT &= ~BIT0;

    P4DIR |= BIT7;
    P4OUT &= ~BIT7;
}

static void TimerA0_TickInit(void)
{
    /* Use ACLK (32,768 Hz crystal on MSP430F5529 LaunchPad)
     * 32768 Hz / 100 Hz = ~328 counts per 10 ms tick */
    TA0CCR0  = 328u - 1u;
    TA0CCTL0 = CCIE;                        /* Enable CCR0 interrupt  */
    TA0CTL   = TASSEL__ACLK | MC__UP | TACLR;
}

/* ---------------------- RTOS TASKS ------------------------ */
static void Task_RedLED(void *p_arg)
{
    (void)p_arg;

    while (1) {
        P1OUT ^= BIT0;                      /* Toggle Red LED         */
        OSTimeDlyHMSM(0u, 0u, 0u, 200u);    /* Delay 200 ms           */
    }
}

static void Task_GreenLED(void *p_arg)
{
    (void)p_arg;

    while (1) {
        P4OUT ^= BIT7;                      /* Toggle Green LED       */
        OSTimeDlyHMSM(0u, 0u, 0u, 500u);    /* Delay 500 ms           */
    }
}

/* ------------------ SYSTEM TICK ISR ----------------------- */
#pragma vector = TIMER0_A0_VECTOR
__interrupt void Timer0_A0_ISR(void)
{
    OSIntEnter();                           /* Notify uC/OS-II of ISR */
    OSTimeTick();                           /* Process RTOS tick      */
    OSIntExit();                            /* Context switch if needed*/
}

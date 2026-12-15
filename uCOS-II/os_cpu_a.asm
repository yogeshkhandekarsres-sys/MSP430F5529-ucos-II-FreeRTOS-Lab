;*******************************************************************************
; uC/OS-II Port for TI MSP430X (Large Code Model / Small Data Model)
; Target: MSP430F5529 LaunchPad | Assembler: TI CCS / CCS Cloud
;*******************************************************************************

    .cdecls C, LIST, "msp430.h"

    .ref    OSRunning
    .ref    OSPrioCur
    .ref    OSPrioHighRdy
    .ref    OSTCBCur
    .ref    OSTCBHighRdy
    .ref    OSIntNesting
    .ref    OSTaskSwHook
    .ref    OSTimeTick
    .ref    OSIntExit

    .def    OS_CPU_SR_Save
    .def    OS_CPU_SR_Restore
    .def    OSStartHighRdy
    .def    OSCtxSw
    .def    OSIntCtxSw
    .def    Timer0_A0_ISR

    .text
    .align 2

;-------------------------------------------------------------------------------
; OS_CPU_SR OS_CPU_SR_Save(void)
; Save Status Register (R2) into R12 (return value) and disable interrupts
;-------------------------------------------------------------------------------
OS_CPU_SR_Save:
    MOV.W   SR, R12
    DINT
    NOP
    RETA

;-------------------------------------------------------------------------------
; void OS_CPU_SR_Restore(OS_CPU_SR cpu_sr)
; Restore Status Register from R12 (first argument)
;-------------------------------------------------------------------------------
OS_CPU_SR_Restore:
    MOV.W   R12, SR
    NOP
    RETA

;-------------------------------------------------------------------------------
; void OSStartHighRdy(void)
; Start the highest priority task ready to run
;-------------------------------------------------------------------------------
OSStartHighRdy:
    CALLA   #OSTaskSwHook

    MOV.B   #1, &OSRunning          ; OSRunning = TRUE

    MOV.W   &OSTCBHighRdy, R12      ; Load SP from OSTCBHighRdy->OSTCBStkPtr
    MOV.W   @R12, SP

    POPM.W  #12, R15                ; Restore R4..R15
    RETI                            ; Pop PC[19:16]+SR and PC[15:0], jump to task

;-------------------------------------------------------------------------------
; void OSCtxSw(void)
; Task-level context switch (called via CALLA from OS_Sched)
;-------------------------------------------------------------------------------
OSCtxSw:
    ; Convert 20-bit CALLA return address on stack into RETI format:
    ; CALLA pushes: [SP+2] = PC[19:16], [SP+0] = PC[15:0]
    ; RETI expects: [SP+2] = PC[15:0],  [SP+0] = PC[19:16] | SR
    PUSH.W  SR                      ; Save SR temporarily
    PUSH.W  R12                     ; Save R12 temporarily

    MOV.W   4(SP), R12              ; Read PC[15:0]
    XCHG.W  6(SP), R12              ; Swap with PC[19:16]; R12 now has PC[19:16]
    SWPB    R12                     ; Shift PC[19:16] into bits 15..12
    RLA.W   R12
    RLA.W   R12
    RLA.W   R12
    RLA.W   R12
    AND.W   #0F000h, R12
    BIS.W   2(SP), R12              ; Combine with saved SR
    MOV.W   R12, 4(SP)              ; Store combined SR+PC[19:16] in RETI slot

    POP.W   R12                     ; Restore R12
    ADD.W   #2, SP                  ; Discard temporary SR slot

    PUSHM.W #12, R15                ; Save R15 down to R4

    MOV.W   &OSTCBCur, R12          ; OSTCBCur->OSTCBStkPtr = SP
    MOV.W   SP, 0(R12)

    CALLA   #OSTaskSwHook

    MOV.B   &OSPrioHighRdy, R12     ; OSPrioCur = OSPrioHighRdy
    MOV.B   R12, &OSPrioCur

    MOV.W   &OSTCBHighRdy, R12      ; OSTCBCur = OSTCBHighRdy
    MOV.W   R12, &OSTCBCur

    MOV.W   @R12, SP                ; SP = OSTCBHighRdy->OSTCBStkPtr

    POPM.W  #12, R15                ; Restore R4..R15
    RETI

;-------------------------------------------------------------------------------
; void OSIntCtxSw(void)
; Interrupt-level context switch (called from OSIntExit)
;-------------------------------------------------------------------------------
OSIntCtxSw:
    CALLA   #OSTaskSwHook

    MOV.B   &OSPrioHighRdy, R12     ; OSPrioCur = OSPrioHighRdy
    MOV.B   R12, &OSPrioCur

    MOV.W   &OSTCBHighRdy, R12      ; OSTCBCur = OSTCBHighRdy
    MOV.W   R12, &OSTCBCur

    MOV.W   @R12, SP                ; SP = OSTCBHighRdy->OSTCBStkPtr

    POPM.W  #12, R15                ; Restore R4..R15
    RETI

;-------------------------------------------------------------------------------
; Timer0_A0_ISR
; 100 Hz (10 ms) System Tick ISR for MSP430F5529
;-------------------------------------------------------------------------------
Timer0_A0_ISR:
    PUSHM.W #12, R15                ; Save all 12 registers (R15..R4)

    INC.B   &OSIntNesting           ; OSIntNesting++
    CMP.B   #1, &OSIntNesting
    JNE     Timer0_A0_ISR_Nested
    MOV.W   &OSTCBCur, R12          ; If first ISR level, save SP to OSTCBCur
    MOV.W   SP, 0(R12)

Timer0_A0_ISR_Nested:
    CALLA   #OSTimeTick             ; Process RTOS tick
    CALLA   #OSIntExit              ; Switch context if higher-priority task woke up

    POPM.W  #12, R15                ; Restore registers if no context switch occurred
    RETI

    .sect   ".int53"                ; TIMER0_A0_VECTOR on MSP430F5529
    .short  Timer0_A0_ISR

    .end

# MSP430F5529 µC/OS-II RTOS Lab Starter Template

This template repository provides a pre-configured **µC/OS-II** kernel setup for the **TI MSP-EXP430F5529LP LaunchPad** using **TI Code Composer Studio (CCS) Cloud**.

## Hardware Pin Mapping (MSP-EXP430F5529LP)
* **Red LED (LED1):** `P1.0`
* **Green LED (LED2):** `P4.7`
* **Pushbutton S1:** `P2.1` (Active Low, internal pull-up required)
* **Pushbutton S2:** `P1.1` (Active Low, internal pull-up required)
* **System Tick Timer:** `Timer_A0` configured at **100 Hz (10 ms tick)** using `ACLK` (32.768 kHz crystal)

## How to Use This Repository in CCS Cloud
1. Click the green **"Use this template"** button on GitHub to create your own personal copy of this repository.
2. Open [TI Developer Zone (CCS Cloud)](https://ti.com) and sign in.
3. Go to **File -> Git -> Clone** and paste your new repository URL.
4. Ensure the target device is set to **MSP430F5529**.
5. Click **Build** (hammer icon) and **Run/Debug** (bug icon) to flash the board over USB.
6. After verifying LED blinking on the kit, commit and push your changes back to GitHub using the left-hand **Source Control (Git)** tab.

## Lab Exercises
* **Experiment 1:** Modify task priorities and `OSTimeDlyHMSM()` delays in `main.c` to observe preemptive scheduling on LED1 (`P1.0`) and LED2 (`P4.7`).
* **Experiment 2:** Add a binary semaphore (`OSSemCreate`) triggered by Pushbutton S1 (`P2.1`) to wake up a high-priority event task.
* **Experiment 3:** Add a mutex (`OSMutexCreate`) to safely share UART (`P4.4`/`P4.5`) output between two tasks.

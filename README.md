MSP430F5529 RTOS Lab (uC/OS-II & FreeRTOS)

This template repository contains kernel source files, MSP430X hardware ports, and starter templates for embedded real-time operating system (RTOS) practicals on the TI MSP430F5529 LaunchPad using Code Composer Studio (CCS).

📁 Repository Structure

MSP430F5529-ucos-II-FreeRTOS-Lab/
├── uCOS-II/        # Micrium uC/OS-II (v2.93) kernel, MSP430 port files, os_cfg.h, and main.c
├── FreeRTOS/       # FreeRTOS kernel, MSP430X port files, FreeRTOSConfig.h, and main.c
├── .gitignore      # Excludes CCS build artifacts (Debug/, *.out, *.obj)
└── README.md       # Setup and lab execution instructions

• uCOS-II/: Contains the core uC/OS-II source (os_core.c, os_task.c, os_sem.c, os_q.c, etc.), architecture port files (os_cpu.h, os_cpu_c.c, os_cpu_a.asm), kernel configuration (os_cfg.h), and starter application (main.c).

• FreeRTOS/: Contains the FreeRTOS kernel source (tasks.c, queue.c, list.c, timers.c, heap management), MSP430X port layer (port.c, portext.asm, portmacro.h), configuration header (FreeRTOSConfig.h), and starter application (main.c).

⚙️ Required Code Composer Studio (CCS) Settings

Because the MSP430F5529 uses the MSP430X architecture with a 20-bit extended address space (128 KB Flash, 8 KB RAM), your CCS project must match the RTOS port's memory model. Mismatched settings will corrupt registers during context switching.
1. Create a New CCS Project:
	• Go to File > New > CCS Project.
	• Target: MSP430F5529
	• Project template: Empty Project (with main.c)
2. Set Processor Memory & Code Model:
	• Right-click your project > Properties > Build > MSP430 Compiler > Processor Options.
	• Specify the code memory model (--code_model): large
	• Specify the data memory model (--data_model): large
3. Configure Include Paths:
	• Go to Properties > Build > MSP430 Compiler > Include Options.
	• Under Add dir to #include search path, add the path to the folder of the RTOS you are using (${PROJECT_ROOT}/uCOS-II or ${PROJECT_ROOT}/FreeRTOS).
4. Verify Heap & Stack Size:
	• Go to Properties > Build > MSP430 Linker > Basic Options.
	• Ensure the C system stack size (--stack_size) is at least 160 bytes (or 256 bytes if using printf / nested ISRs).

🚀 Student Lab Instructions


Step 1: Create Your Own Copy from This Template

1. Click the green Use this template button at the top right of this GitHub repository and select Create a new repository.
2. Name your repository (e.g., MSP430-RTOS-Practicals-<YourName>) and clone it to your lab workstation:bash
git clone https://github.com/<your-username>/<your-repo-name>.git
Use code with caution.

Step 2: Set Up Your Lab Project

1. Open Code Composer Studio (CCS) and create an empty MSP430F5529 project.
2. Copy the contents of either uCOS-II/ or FreeRTOS/ into your CCS project directory (replace the default main.c).
3. Apply the Large Code / Large Data Model and Include Path settings listed above.

Step 3: Build, Flash, and Debug

1. Connect the MSP-EXP430F5529LP LaunchPad via USB.
2. Click Project > Build All (Ctrl + B) and verify there are 0 errors.
3. Click Run > Debug (F11) to flash the firmware onto the board and start execution.

🛠️ Common Troubleshooting

• Program hangs in _c_int00 or resets continuously: Check if the Watchdog Timer is disabled (WDTCTL = WDTPW | WDTHOLD;) at the start of main() before starting the RTOS scheduler.

• Hard fault / stack corruption on first task switch: Double-check that both --code_model=large and --data_model=large are selected in Processor Options.

• Unresolved symbol errors (OSStart, vTaskStartScheduler): Ensure all .c and .asm kernel files inside uCOS-II/ or FreeRTOS/ are included in the active CCS build (not grayed out/excluded).

# STM32
**Milestone 1: Bare-Metal Blinky**

**Course:** SKEE3223 Microprocessors, UTM
**Name / Matric No.:** (MUHAMMAD AFIQ DANISH BIN MOHD SHARIZAN) / (A25KE0282)
**Board / IDE:** Nucleo-F446RE, Keil µVision 5 (ST-Link)

## 1. Introduction
This milestone introduces bare-metal programming on the STM32F446RE (ARM Cortex-M4). Instead of using HAL or Arduino libraries, the registers are programmed directly through CMSIS. The task is to blink the on-board LED LD2, connected to pin PA5, at about 1 Hz. No extra components are needed.

## 2. Objectives
- To enable a peripheral clock through the RCC unit.
- To configure a GPIO pin as a push-pull output using the MODER, OTYPER and PUPDR registers.
- To control the LED atomically using the BSRR register.
- To create a software delay and blink the LED at about 1 Hz.

## 3. Methodology
1. **Clock gating:** `RCC->AHB1ENR |= (1U << 0);` enables the GPIOA clock, because peripherals have no clock after reset.
2. **Pin setup:** the `MODER5` field (bits 11:10) is cleared and then set to `01` (output). The whole register is never written with `=`, so the debugger pins PA13 and PA14 stay unchanged. PA5 is set to push-pull with no pull-up or pull-down.
3. **LED control:** `GPIOA->BSRR` bit 5 turns the LED on and bit 21 turns it off. Only the chosen pin changes, and the write cannot be interrupted halfway.
4. **Delay:** `delay_ms()` is a `volatile` counting loop of about 1600 passes per millisecond at the 16 MHz clock.
5. **Main loop:** inside `while (1)`: LED on, 500 ms delay, LED off, 500 ms delay.

| Register | Field | Value | Purpose |
|---|---|---|---|
| `RCC->AHB1ENR` | bit 0 | 1 | GPIOA clock on |
| `GPIOA->MODER` | bits 11:10 | 01 | PA5 output |
| `GPIOA->OTYPER` | bit 5 | 0 | push-pull |
| `GPIOA->PUPDR` | bits 11:10 | 00 | no pull |
| `GPIOA->BSRR` | bit 5 / 21 | 1 | LED on / off |

## 4. Results and Discussion
The code builds without errors and runs on the board. LD2 blinks about once per second, on for **0.5 s and off for 0.5 s** and on for **1.0 s and off 1.0 s**




https://github.com/user-attachments/assets/c1a185e5-591f-4f5c-9430-f80bb7f4f853



The delay is a software loop, so its timing depends on compiler optimisation and flash wait states. The constant 1600 can be adjusted until the blink is close to 1 Hz. 

## 5. Conclusion
Milestone 1 shows that a peripheral works only after its clock is enabled, and that a GPIO pin can be configured and controlled directly through its registers. Using clear-then-set on MODER and BSRR for switching keeps other pins safe. This is the base for the later milestones, which add input, serial communication and the ADC.

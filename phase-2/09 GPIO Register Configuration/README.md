# Block 09 — GPIO Register Configuration

## 1. Overview

GPIO (General Purpose Input/Output) allows a microcontroller to communicate with external hardware through physical pins.

GPIO register configuration involves configuring the operating mode and electrical characteristics of GPIO pins by accessing hardware registers.

**Platform:** STM32F446RE  
**Programming Language:** Embedded C  
**Configuration Method:** Direct Register-Level Programming

## 2. GPIO Registers

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enables the GPIO peripheral clock |
| GPIOx_MODER | Selects GPIO operating mode |
| GPIOx_OTYPER | Selects push-pull or open-drain output |
| GPIOx_OSPEEDR | Configures output speed |
| GPIOx_PUPDR | Configures pull-up and pull-down resistors |
| GPIOx_ODR | Controls output data states |
| GPIOx_BSRR | Sets or resets individual GPIO output bits |

## 3. GPIO Operating Modes

The GPIOx_MODER register uses two bits per pin.

| Configuration | Mode |
|---|---|
| 00 | Input |
| 01 | General-purpose output |
| 10 | Alternate Function |
| 11 | Analog |

## 4. Output Configuration

### Output Type — GPIOx_OTYPER

- 0: Push-pull
- 1: Open-drain

### Output Speed — GPIOx_OSPEEDR

- 00: Low
- 01: Medium
- 10: High
- 11: Very high

### Pull-up / Pull-down — GPIOx_PUPDR

- 00: No pull-up or pull-down
- 01: Pull-up
- 10: Pull-down
- 11: Reserved

## 5. Output Data Registers

**GPIOx_ODR — Output Data Register**

Controls the output state of GPIO pins.

**GPIOx_BSRR — Bit Set/Reset Register**

- Lower 16 bits: Set corresponding GPIO pins.
- Upper 16 bits: Reset corresponding GPIO pins.

BSRR allows individual output pins to be updated without a read-modify-write operation on ODR.

## 6. Register-Level Configuration Sequence

The general configuration sequence is:

1. Enable the GPIO peripheral clock through RCC.
2. Configure the pin mode using MODER.
3. Configure output type using OTYPER.
4. Configure output speed using OSPEEDR.
5. Configure pull-up/pull-down using PUPDR.
6. Control the output using ODR or BSRR.

## 7. Practical Example — PA5 LED Control

An LED connected to PA5 can be controlled through direct register access.

Configuration:

- GPIOA clock enabled.
- PA5 configured as general-purpose output.
- Push-pull output selected.
- Low output speed selected.
- Internal pull-up and pull-down disabled.
- BSRR used to set PA5 HIGH.

The implementation is available in `gpio_register_configuration.c`.

## 8. Important Concepts

- GPIO registers are memory-mapped peripheral registers.
- CMSIS device definitions provide register access through structures and pointers.
- The CPU writes configuration values into peripheral registers.
- GPIO hardware interprets these values and controls the physical pin.
- The `volatile` qualifier is important for correct hardware register access.
- Output speed should be selected according to electrical requirements, not automatically set to maximum.

## 9. Automotive Relevance

GPIO configuration is used in automotive ECU firmware to interface with digital sensors, switches, status signals and external driver circuits.

For example, an ECU can configure a GPIO output to control an external relay-driver circuit.

High-current automotive loads require appropriate external driver circuitry rather than direct connection to an MCU GPIO pin.

## 10. Key Takeaways

- MODER determines the pin operating mode.
- OTYPER determines the output type.
- OSPEEDR determines output transition speed.
- PUPDR configures internal pull resistors.
- ODR controls output data.
- BSRR provides individual bit set/reset operations.
- RCC clock enable is required before GPIO peripheral configuration.

---

**Learning Block:** Phase 2 — Embedded Engineering Depth  
**Block:** 09 — GPIO Register Configuration

# Block 12 — GPIO Modes and Configuration

## Objective
Understand STM32 GPIO operating modes and configure GPIO pins at register level.

## 1. GPIO Operating Modes

STM32 GPIO supports four operating modes, selected through the `MODER` register.

| MODER bits | Mode | Purpose |
|---|---|---|
| 00 | Input | Receives digital signals |
| 01 | Output | Sends digital signals |
| 10 | Alternate Function | Connects pins to internal peripherals |
| 11 | Analog | Supports analog peripheral functionality |

Each GPIO pin uses two bits in the MODER register.

Bit position = 2 × Pin Number.

## 2. Important GPIO Configuration Registers

| Register | Function |
|---|---|
| MODER | Selects GPIO operating mode |
| OTYPER | Selects Push-pull or Open-drain output |
| OSPEEDR | Configures output transition speed |
| PUPDR | Configures Pull-up and Pull-down resistors |
| AFRL | Selects alternate functions for pins 0–7 |
| AFRH | Selects alternate functions for pins 8–15 |

### OTYPER — Output Type

- 0: Push-pull
- 1: Open-drain

Push-pull actively drives HIGH and LOW. Open-drain actively drives LOW and releases the pin for an external pull-up to establish HIGH.

### OSPEEDR — Output Speed

Controls GPIO output transition speed.

Available settings:
- Low
- Medium
- High
- Very High

Higher output speed can increase switching noise and EMI.

### PUPDR — Pull Configuration

| Bits | Configuration |
|---|---|
| 00 | No pull |
| 01 | Pull-up |
| 10 | Pull-down |
| 11 | Reserved |

Pull-up and pull-down resistors prevent floating input conditions by establishing a default logic level.

### AFRL and AFRH — Alternate Function Selection

- AFRL: Pins 0–7.
- AFRH: Pins 8–15.

Each pin has a 4-bit alternate function selection.

MODER selects Alternate Function mode, while AFRL/AFRH selects the actual peripheral function.

## 3. Register-Level Configuration

Example: Configure PA5 as a general-purpose output.

| Configuration | Setting |
|---|---|
| MODER | Output (01) |
| OTYPER | Push-pull (0) |
| OSPEEDR | Low speed (00) |
| PUPDR | No pull (00) |

Refer to `gpio_modes_configuration.c` for the Embedded C implementation.

## 4. Important Concepts

- GPIO mode determines the primary function of a physical pin.
- GPIO configuration determines additional electrical characteristics.
- Input mode receives external digital signals.
- Output mode allows firmware to control digital signals.
- Alternate Function mode connects pins to internal peripherals such as UART, SPI and timers.
- Analog mode supports analog peripheral connections such as ADC.
- Floating inputs can produce unpredictable logic readings.
- GPIO configuration registers connect firmware decisions to physical pin behaviour.

## 5. Practical Relevance

GPIO configuration is fundamental to:
- Digital sensor interfacing.
- LED and control signal operation.
- Peripheral communication.
- ECU input/output interfacing.
- Hardware and firmware integration.

## 6. Key Takeaway

GPIO configuration determines how STM32 pins interact with external hardware and internal peripherals. Understanding the GPIO registers is essential for register-level microcontroller programming.

**MCU:** STM32F446RE  
**Phase:** 2 — Embedded Engineering Depth  
**Block:** 12 — GPIO Modes and Configuration

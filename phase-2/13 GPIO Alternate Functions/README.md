# Block 13 — GPIO Alternate Functions

## 1. Overview

GPIO Alternate Function (AF) allows an STM32 GPIO pin to connect to an internal peripheral signal instead of operating as a normal GPIO input or output.

It enables peripherals such as:
- USART
- SPI
- I2C
- Timers
- PWM outputs

A single physical GPIO pin can support multiple possible functions. The required function is selected through GPIO configuration registers.

This mechanism is called **pin multiplexing**.

## 2. Working Principle

The alternate function configuration involves two main steps:

1. Configure the GPIO pin to Alternate Function mode.
2. Select the required peripheral function using the alternate function selection field.

The internal pin-multiplexing hardware then establishes the connection between the selected peripheral signal and the physical GPIO pin.

The peripheral performs its operation, while the GPIO alternate function provides the physical signal connection.

## 3. Important Registers

### A. GPIOx_MODER

Selects the operating mode of each GPIO pin.

Each pin uses two bits.

| Bits | Mode |
|---|---|
| 00 | Input |
| 01 | General-purpose output |
| 10 | Alternate Function |
| 11 | Analog |

For alternate function operation, the corresponding MODER field must be configured as `10`.

### B. GPIOx_AFRL and GPIOx_AFRH

These registers select the specific alternate function.

- AFRL: Configures pins 0–7.
- AFRH: Configures pins 8–15.

Each pin has a 4-bit alternate function selection field.

Available selections are AF0–AF15.

**Important:** The meaning of an AF number depends on the particular GPIO pin and MCU. Refer to the STM32 datasheet for valid pin-to-peripheral mappings.

## 4. Example: PA2 as USART2_TX

For STM32F446RE:

| Configuration | Value |
|---|---|
| GPIO Pin | PA2 |
| Peripheral | USART2 |
| Signal | TX |
| Alternate Function | AF7 |
| MODER[5:4] | 10 |
| AFRL[11:8] | 0111 |

Configuration:

- PA2 is configured in Alternate Function mode.
- AF7 is selected for PA2.
- USART2 generates the transmission signal.
- Internal hardware routes the USART2_TX signal to PA2.

## 5. Register Configuration Summary

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enables GPIO port clock |
| GPIOx_MODER | Selects GPIO operating mode |
| GPIOx_AFRL | Selects AF for pins 0–7 |
| GPIOx_AFRH | Selects AF for pins 8–15 |

Other GPIO registers, such as OTYPER, OSPEEDR and PUPDR, may also require configuration depending on the peripheral's electrical requirements.

## 6. Important Engineering Concepts

- MODER selects Alternate Function mode.
- AFRL/AFRH select the particular peripheral signal.
- Selecting an AF number alone does not configure the pin for Alternate Function mode.
- One physical pin cannot simultaneously perform multiple selected alternate functions.
- Not every peripheral is available on every GPIO pin.
- The datasheet determines the valid alternate function mapping.
- GPIO alternate function configuration and peripheral initialization are separate operations.

## 7. Practical Application

USART2 serial transmission:

1. Enable the GPIOA clock.
2. Configure PA2 as Alternate Function mode.
3. Select AF7 for PA2.
4. Configure USART2 separately.
5. Write data to the USART transmit data register.
6. USART2 generates the serial signal.
7. The signal reaches the physical PA2 pin through internal hardware routing.

## 8. Key Takeaways

1. Alternate Function connects GPIO pins to internal peripheral signals.
2. MODER configures the pin operating mode.
3. AFRL and AFRH select the alternate function.
4. Pin multiplexing allows multiple possible functions on one physical pin.
5. Correct GPIO and peripheral configuration are both necessary for successful operation.

---

**Block:** 13  
**Topic:** GPIO Alternate Functions  
**MCU Reference:** STM32F446RE  
**Learning Track:** Phase 2 — Embedded Engineering Depth

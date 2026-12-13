
# Block 11 — GPIO Input/Output Configuration

## 1. Introduction

GPIO (General Purpose Input/Output) allows a microcontroller to interact with external hardware through its physical pins.

A GPIO pin can operate in different modes:

- Input: Receives digital signals from external devices.
- Output: Sends digital signals to external devices.
- Alternate Function: Connects the pin to an internal peripheral.
- Analog: Configures the pin for analog operation.

This block focuses on GPIO input and output configuration using STM32F4 registers.

## 2. GPIO Configuration Sequence

The basic GPIO initialization sequence is:

1. Enable the GPIO peripheral clock through RCC.
2. Configure the pin mode using MODER.
3. Configure electrical properties using PUPDR, OTYPER and OSPEEDR when required.
4. Read input signals using IDR.
5. Control output signals using ODR or BSRR.

## 3. Important GPIO Registers

| Register | Purpose |
|---|---|
| RCC_AHB1ENR | Enables GPIO peripheral clocks |
| MODER | Selects GPIO operating mode |
| PUPDR | Configures pull-up/pull-down resistors |
| OTYPER | Selects output type |
| OSPEEDR | Configures output speed |
| IDR | Reads input pin states |
| ODR | Controls output pin states |
| BSRR | Sets or resets individual output bits |

### 3.1 MODER — GPIO Mode Register

Each GPIO pin uses two bits.

| Bits | Mode |
|---|---|
| 00 | Input |
| 01 | General-purpose output |
| 10 | Alternate function |
| 11 | Analog |

Example: PA5 uses MODER bits 11:10.

```c
GPIOA->MODER &= ~(3U << 10);
GPIOA->MODER |=  (1U << 10);
```

This configures PA5 as a general-purpose output.

### 3.2 IDR — Input Data Register

Reads the actual digital input state of GPIO pins.

```c
if (GPIOA->IDR & (1U << 0))
{
    // PA0 is HIGH
}
```

A non-zero result indicates HIGH; zero indicates LOW.

### 3.3 ODR — Output Data Register

Controls the output state of GPIO pins.

```c
GPIOA->ODR |= (1U << 5);    // PA5 HIGH
GPIOA->ODR &= ~(1U << 5);   // PA5 LOW
```

### 3.4 BSRR — Bit Set/Reset Register

Allows individual output pins to be set or reset atomically.

- Bits 0–15: Set corresponding output bits.
- Bits 16–31: Reset corresponding output bits.

```c
GPIOA->BSRR = (1U << 5);        // PA5 HIGH
GPIOA->BSRR = (1U << 21);       // PA5 LOW
```

BSRR avoids read-modify-write operations when changing individual output pins.

### 3.5 PUPDR — Pull-up/Pull-down Register

Configures internal pull resistors.

| Bits | Configuration |
|---|---|
| 00 | No pull-up/pull-down |
| 01 | Pull-up |
| 10 | Pull-down |
| 11 | Reserved |

Pull-up and pull-down resistors establish a defined default input level and prevent floating inputs.

## 4. GPIO and Hardware Relationship

Firmware → GPIO Registers → GPIO Peripheral → Physical Pin → External Hardware.

- MODER determines the operating mode.
- IDR reads the electrical input state.
- ODR controls the output state.
- BSRR provides atomic output set/reset operations.
- PUPDR establishes a default input voltage level.

The GPIO hardware performs the actual electrical interaction based on the firmware configuration.

## 5. Practical Example

### Push Button Controlling an LED

Hardware connections:

- PA0: Push button input.
- PA5: LED output.
- Button connects PA0 to GND when pressed.
- Internal pull-up is enabled on PA0.

Working:

1. PA0 is configured as input with pull-up.
2. PA5 is configured as output.
3. When the button is released, PA0 reads HIGH.
4. When pressed, PA0 reads LOW.
5. Firmware detects LOW and turns ON the LED.
6. Releasing the button turns OFF the LED.

## 6. Engineering Considerations

- Enable the GPIO peripheral clock before configuring GPIO registers.
- Select the correct pin mode for the intended hardware operation.
- Use pull-up or pull-down resistors when an input requires a defined default state.
- Configure output type according to the electrical requirements.
- Use BSRR for atomic individual-bit output updates.
- Ensure external voltage levels are compatible with the MCU pin specifications.

## 7. Key Takeaways

- GPIO enables communication between the MCU and external hardware.
- MODER selects the pin operating mode.
- IDR reads input states.
- ODR controls output states.
- BSRR provides atomic set/reset operations.
- PUPDR configures internal pull resistors.
- RCC enables the GPIO peripheral clock.

## 8. Practical Implementation

Refer to:

`11-gpio-input-output-configuration.c`

The C implementation demonstrates STM32 GPIO clock enabling, input/output configuration, pull-up configuration, input reading and output control using BSRR.

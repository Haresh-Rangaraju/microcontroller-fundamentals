# Block 8 — GPIO Architecture

## 1. Overview

GPIO (General Purpose Input/Output) is the hardware interface that allows a microcontroller to communicate with external electronic devices.

In STM32 microcontrollers, GPIO pins can operate in four modes:

- **Input:** Receives external digital signals.
- **Output:** Sends digital signals to external devices.
- **Alternate Function:** Connects a physical pin to an internal peripheral such as UART, SPI or I2C.
- **Analog:** Connects a pin to internal analog circuitry such as an ADC.

GPIO architecture consists of input circuitry, output drivers, pin multiplexing and configuration registers.

## 2. Internal GPIO Architecture

The main components of GPIO architecture are:

### 2.1 Input Path
- Receives electrical signals from external hardware.
- Input circuitry detects the digital logic level.
- The detected value is available through the Input Data Register (IDR).
- Firmware reads IDR to determine whether the pin is HIGH or LOW.

### 2.2 Output Path
- Receives output data from the GPIO registers.
- The output driver generates the corresponding electrical signal.
- The physical pin drives the connected external hardware.
- Output states are controlled through ODR or BSRR.

### 2.3 Pin Multiplexer (MUX)
- Selects which internal function connects to a physical pin.
- Supports GPIO and alternate peripheral functions.
- Allows one physical pin to support multiple hardware functions.

### 2.4 Analog Path
- Connects the physical pin to internal analog circuitry.
- Used for analog operations such as ADC input measurement.

## 3. GPIO Ports and Pins

STM32 organizes GPIO pins into groups called ports.

Examples:
- GPIOA
- GPIOB
- GPIOC
- GPIOD

Individual pins are identified using their port and pin number.

Examples:
- PA0 = GPIO Port A, Pin 0.
- PA1 = GPIO Port A, Pin 1.
- PB5 = GPIO Port B, Pin 5.

Grouping pins into ports allows the MCU to manage them through a common set of peripheral registers.

## 4. Important GPIO Registers

| Register | Function |
|---|---|
| MODER | Selects GPIO operating mode |
| OTYPER | Selects push-pull or open-drain output |
| OSPEEDR | Configures output speed |
| PUPDR | Configures pull-up/pull-down resistors |
| IDR | Reads input pin values |
| ODR | Holds output data values |
| BSRR | Sets or resets individual output pins |
| AFRL | Selects alternate functions for pins 0–7 |
| AFRH | Selects alternate functions for pins 8–15 |

### MODER Configuration

Each GPIO pin uses two bits in MODER.

| Bits | Mode |
|---|---|
| 00 | Input |
| 01 | General-purpose output |
| 10 | Alternate function |
| 11 | Analog |

## 5. MCU and Hardware Relationship

### GPIO Clock
- GPIO peripherals require their clocks to be enabled.
- STM32F446RE GPIO ports are connected to the AHB1 bus.
- RCC (Reset and Clock Control) manages peripheral clock enabling.
- RCC_AHB1ENR contains the GPIO clock-enable bits.

### CPU and GPIO Registers
GPIO uses memory-mapped peripheral registers.

The CPU accesses these registers through the microcontroller's bus system.

Basic operation:

1. CPU executes an instruction.
2. CPU reads or writes a GPIO register.
3. GPIO hardware responds to the register value.
4. The physical pin behaves according to its configuration.

Software controls the configuration, while GPIO hardware produces the actual electrical behaviour.

## 6. Practical Example — LED Control

An LED connected to an STM32 GPIO pin through a current-limiting resistor can be controlled using GPIO output mode.

Operation:

1. Enable the corresponding GPIO peripheral clock.
2. Configure the pin as output using MODER.
3. Select the output type using OTYPER.
4. Set the output state using ODR or BSRR.
5. The output driver generates the electrical signal.
6. The LED turns ON or OFF depending on the output state and circuit polarity.

## 7. Engineering Considerations

- Separate input and output circuitry supports signal reception and transmission.
- Alternate-function multiplexing improves physical pin utilization.
- Pull-up and pull-down resistors prevent undefined floating input states.
- GPIO clock enabling is necessary for normal peripheral operation.
- BSRR supports atomic pin set/reset operations.
- Output speed configuration affects signal transition characteristics.

## 8. Key Takeaways

1. GPIO provides the interface between the MCU and external hardware.
2. GPIO supports Input, Output, Alternate Function and Analog modes.
3. Input buffers detect signals; output drivers generate electrical signals.
4. MUX selects the internal function connected to a physical pin.
5. GPIO registers control pin configuration and operation.
6. RCC enables the GPIO peripheral clock.
7. The CPU communicates with GPIO through memory-mapped registers.

## 9. Platform

- Microcontroller family: STM32F4
- Target development board: STM32 Nucleo-F446RE
- Peripheral: GPIO
- Learning phase: Phase 2 — Embedded Engineering Depth
- Block: 8 — GPIO Architecture

# Block 7 — Register-Level Programming Concepts

## 1. Introduction

Register-level programming is the process of directly reading from and writing to microcontroller hardware registers to configure and control peripherals.

A register is a storage location inside the microcontroller that holds configuration, control, status, or data information.

Registers provide the interface through which software communicates with hardware peripherals.

## 2. Why Register-Level Programming Is Needed

Microcontroller peripherals require configuration before performing their intended operations.

Register-level programming allows the CPU to configure peripherals such as:

- GPIO
- Timers
- ADC
- UART
- SPI
- I2C

It provides precise control over peripheral configuration and helps engineers understand how software instructions affect hardware behaviour.

## 3. How Register-Level Programming Works

The basic operation follows this sequence:

1. CPU executes an Embedded C instruction.
2. Software accesses a specific hardware register address.
3. The CPU performs a register read or write operation.
4. The peripheral receives the register access.
5. The peripheral updates its configuration or state.
6. The hardware performs the corresponding operation.

**Working flow:**

CPU → Embedded C instruction → Register address → Register modification → Peripheral configuration → Hardware operation.

## 4. Important Internal Concepts

### 4.1 Memory-Mapped I/O

Memory-mapped I/O is a technique in which hardware peripheral registers are assigned specific addresses within the microcontroller's address space.

The CPU accesses these registers using memory read and write operations.

Hardware registers are not ordinary RAM locations, even though they are accessed through addresses.

Writing to a hardware register can change the actual behaviour of a peripheral.

### 4.2 Register Address

Every hardware register has a specific address.

Examples of STM32 GPIO registers:

| Register | Function |
|---|---|
| MODER | Configures GPIO pin operating modes |
| OTYPER | Configures output type |
| OSPEEDR | Configures output speed |
| PUPDR | Configures pull-up/pull-down |
| IDR | Reads input pin states |
| ODR | Stores output pin states |
| BSRR | Sets or resets output pins |

### 4.3 Register Bits and Bit Fields

Registers contain multiple bits.

Individual bits or groups of bits control specific hardware functions.

For example, STM32 GPIO MODER is a 32-bit register. Each GPIO pin uses two bits to select its operating mode.

For PA5:

| Bits | Configuration |
|---|---|
| 00 | Input mode |
| 01 | General-purpose output mode |
| 10 | Alternate function mode |
| 11 | Analog mode |

PA5 is controlled by MODER bits 11:10.

### 4.4 Register Read and Write Operations

**Read:** Retrieves register contents to examine configuration or hardware status.

Example: Reading GPIO IDR to determine the input pin state.

**Write:** Changes register contents to configure hardware or initiate an operation.

Example: Writing to GPIO BSRR to set an output pin HIGH.

Registers may have different access behaviours, including read-only, write-only, and read/write.

### 4.5 Bit Manipulation

Bitwise operations are used to modify selected register bits.

| Operation | Purpose |
|---|---|
| AND (`&`) | Clear selected bits or examine bits |
| OR (`\|`) | Set selected bits |
| XOR (`^`) | Toggle selected bits |
| NOT (`~`) | Invert bits |

Examples:

Set bit 5:

```c
GPIOA->ODR |= (1U << 5);
```

Clear bit 5:

```c
GPIOA->ODR &= ~(1U << 5);
```

Toggle bit 5:

```c
GPIOA->ODR ^= (1U << 5);
```

These read-modify-write operations are not automatically atomic. Concurrent access to the same register requires appropriate care.

## 5. MCU and Hardware Relationship

In an STM32 microcontroller, the CPU communicates with peripherals through the bus system.

The relationship is:

1. CPU executes instructions.
2. Memory system provides access to memory-mapped peripheral addresses.
3. Peripheral bus carries register access transactions.
4. Peripheral receives configuration through its registers.
5. Hardware performs the corresponding operation.
6. Physical pins interact with external circuits.

### RCC — Reset and Clock Control

RCC controls peripheral clock availability.

For example, in STM32F4, GPIOA's peripheral clock is enabled using the GPIOAEN bit in RCC_AHB1ENR.

```c
RCC->AHB1ENR |= (1U << 0);
```

The GPIO peripheral clock must be enabled before normal GPIO configuration and operation.

**Important distinction:**

- RCC registers control peripheral clock availability.
- GPIO registers control GPIO configuration and operation.

## 6. Practical STM32 Example

### Configuring PA5 as an Output

The operation involves three steps:

1. Enable GPIOA peripheral clock.
2. Configure PA5 as a general-purpose output.
3. Set PA5 HIGH.

```c
RCC->AHB1ENR |= (1U << 0);

GPIOA->MODER &= ~(3U << 10);
GPIOA->MODER |=  (1U << 10);

GPIOA->BSRR = (1U << 5);
```

**Explanation:**

- `RCC->AHB1ENR`: Enables the GPIOA peripheral clock.
- `GPIOA->MODER`: Configures the operating mode of PA5.
- `GPIOA->BSRR`: Sets PA5 HIGH.

PA5 uses MODER bits 11:10.

Clearing both bits and setting bit 10 produces `01`, selecting general-purpose output mode.

Writing bit 5 to BSRR sets PA5 HIGH without requiring a read-modify-write operation on ODR.

## 7. Engineering Reasoning

- Peripheral clocks must be enabled because the peripheral requires a clock to operate.
- MODER bits must be cleared before setting the desired configuration to avoid retaining an incorrect previous mode.
- BSRR provides a dedicated mechanism for setting and resetting GPIO pins.
- Incorrect register configuration can cause unintended peripheral behaviour.
- Register-level understanding helps engineers debug hardware-software integration problems.

## 8. Automotive Relevance

Register-level programming is relevant in automotive ECUs.

It is used when configuring and controlling microcontroller peripherals connected to vehicle electronics.

Examples include:

- GPIO for digital inputs and outputs.
- Timer registers for timing operations.
- ADC registers for sensor measurements.
- Communication peripheral registers for vehicle electronics interfaces.

Understanding registers helps embedded engineers investigate peripheral configuration and hardware-software integration problems.

## 9. Key Takeaways

1. Register-level programming directly controls hardware through registers.
2. Memory-mapped I/O allows the CPU to access peripheral registers using addresses.
3. Registers contain bits and bit fields representing hardware configurations.
4. Bitwise operations modify selected register bits.
5. RCC controls peripheral clock availability.
6. Peripheral registers determine hardware configuration and operation.
7. Software register modifications ultimately influence physical hardware behaviour.

## 10. Files

- `README.md` — Register-level programming concepts and STM32 hardware interaction.
- `register_level_gpio.c` — STM32F4 GPIO register-level configuration example.

**Block 7 completed — Register-Level Programming Concepts.**

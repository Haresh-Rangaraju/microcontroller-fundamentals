
# Block 6 — Memory-Mapped Registers

## 1. What are Memory-Mapped Registers?

Memory-mapped registers are special hardware registers assigned specific addresses within the microcontroller's memory address space.

They allow the CPU to communicate with and control hardware peripherals using ordinary memory read and write operations.

Examples:
- GPIO registers
- Timer registers
- ADC registers
- Communication peripheral registers

**Key Point:** Memory-mapped registers provide an address-based interface between software and hardware.

---

## 2. Why are They Needed?

The CPU needs a mechanism to configure, control and monitor peripheral hardware.

Memory-mapped registers provide this mechanism.

For example, to control a GPIO pin, firmware needs to:
- Configure the pin mode.
- Set the output HIGH or LOW.
- Read the input condition.

The CPU performs these operations by accessing the corresponding GPIO registers.

---

## 3. How Do They Work?

1. The microcontroller assigns specific addresses to peripheral registers.
2. Firmware requests a read or write operation through the CPU.
3. Address-decoding hardware identifies the target address.
4. The access is directed to the corresponding peripheral.
5. The peripheral responds to the operation.
6. The hardware behaviour changes according to the register operation.

### Working Flow

Firmware → CPU → Register Address → Address Decoding → Peripheral → Hardware Action

---

## 4. Important Internal Concepts

### 4.1 Memory Address Space

Memory address space is the range of addresses accessible by the CPU.

Important regions include:

| Region | Purpose |
|---|---|
| Flash | Stores program code and constants |
| SRAM | Stores runtime variables and data |
| Peripheral registers | Control and monitor hardware peripherals |

Peripheral registers occupy addresses within the microcontroller's address space but are not ordinary RAM locations.

### 4.2 Register Address

Every memory-mapped register has a specific address.

The CPU uses this address to identify the register it wants to access.

### 4.3 Register Bits and Bit Fields

A hardware register consists of multiple bits.

Individual bits or groups of bits control specific peripheral functions or represent hardware status.

Example: STM32 GPIO `MODER` register.

Each GPIO pin has two mode bits:

| Bit Configuration | Function |
|---|---|
| 00 | Input mode |
| 01 | General-purpose output mode |
| 10 | Alternate function mode |
| 11 | Analog mode |

For PA5:

`MODER[11:10] = 01`

This configures PA5 as a general-purpose output.

### 4.4 Register Read and Write

**Read:** CPU retrieves information from a register.

Example: Reading `GPIOx_IDR` to obtain the current input logic level.

**Write:** CPU sends a value to a register.

Example: Writing to `GPIOx_ODR` to control an output pin.

Register access permissions depend on the hardware specification. Registers may be read-only, write-only or read/write.

---

## 5. MCU / Hardware Relationship

The main components involved are:

1. CPU — Executes firmware instructions.
2. Memory system — Provides access to memory and peripheral address regions.
3. Peripheral — Provides hardware functionality.
4. Peripheral registers — Provide control and status interfaces.
5. Physical pins — Connect internal peripheral functionality to external circuits.

When the CPU writes to a GPIO output register:

- The CPU performs a write operation.
- The access reaches the GPIO peripheral.
- The GPIO hardware updates its output control.
- The corresponding physical pin produces the configured logic level.

**Important:** The CPU does not directly generate the electrical output. The GPIO peripheral produces the output based on its register configuration.

---

## 6. STM32 GPIO Example

Consider configuring STM32 GPIOA pin PA5 as an output.

### Register 1: GPIOA_MODER

Purpose: Configures the operating mode of GPIOA pins.

PA5 uses bits [11:10].

`MODER[11:10] = 01`

This configures PA5 as a general-purpose output.

### Register 2: GPIOA_ODR

Purpose: Controls the output state of GPIO pins.

- Bit 5 = 1 → Requests HIGH output.
- Bit 5 = 0 → Requests LOW output.

### Register 3: GPIOA_IDR

Purpose: Reads the input logic levels of GPIO pins.

**Understanding:**

- MODER → Configures pin mode.
- ODR → Controls output state.
- IDR → Reads input state.

These registers are memory-mapped and accessed through their assigned addresses.

---

## 7. Engineering Reasoning

### Why are memory-mapped registers used?

They provide a consistent address-based mechanism for the CPU to access peripheral hardware.

### Why does changing a register bit affect hardware?

Register bits are connected to the peripheral's internal control and status logic. Modifying them changes the corresponding hardware configuration or control state.

### Why are different registers required?

Different registers perform different functions.

For example:
- MODER configures GPIO operating mode.
- ODR controls GPIO output.
- IDR reads GPIO input.

### What happens if the wrong register address is accessed?

The CPU may access an unintended register or memory region, potentially causing incorrect hardware behaviour or a processor fault.

---

## 8. Automotive Connection

Memory-mapped registers are fundamental to automotive ECU firmware.

They provide the interface for controlling and monitoring:
- GPIO-connected sensors and actuators.
- Timer peripherals.
- ADC peripherals.
- CAN and SPI communication peripherals.

For example, ECU firmware accesses ADC control and status registers to configure and monitor analog sensor acquisition.

---

## 9. Key Points to Remember

1. Memory-mapped registers are hardware registers assigned specific memory addresses.
2. CPU accesses peripheral registers using read and write operations.
3. Peripheral registers are different from ordinary RAM.
4. Address decoding directs accesses to the appropriate peripheral.
5. Register bits control hardware configuration or represent hardware status.
6. Changing register values can change physical hardware behaviour.
7. STM32 GPIO MODER, ODR and IDR are examples of memory-mapped registers.

---

## 10. Interview Questions

### Q1. What are memory-mapped registers, and why are they used?

Memory-mapped registers are hardware registers assigned specific addresses within the microcontroller's memory address space. They provide an interface between the CPU and peripheral hardware, allowing firmware to configure, control and monitor peripherals using read and write operations.

### Q2. How does the CPU communicate with a peripheral?

The CPU accesses the peripheral's assigned register address. Address-decoding hardware identifies the target and directs the operation to the corresponding peripheral. The peripheral responds to the read or write operation.

### Q3. What is the difference between RAM and peripheral registers?

RAM stores program data and runtime variables. Peripheral registers control or monitor hardware operations. Both are accessed through addresses, but their purposes and hardware behaviour are different.

### Q4. How do register bits control peripheral behaviour?

Register bits are connected to the peripheral's internal control logic. Changing these bits modifies the corresponding hardware configuration or control state. For example, STM32 GPIO MODER bits select the operating mode of a GPIO pin.

### Q5. What happens when firmware writes to a GPIO output register?

The CPU generates a write operation to the GPIO output register address. The access reaches the GPIO peripheral, which updates its output control and drives the corresponding physical pin according to the configured logic level.

---

## Block Completion

**Block:** 06 — Memory-Mapped Registers

**Phase:** Phase 2 — Embedded Engineering Depth

**Category:** Microcontroller Fundamentals

**Status:** Completed

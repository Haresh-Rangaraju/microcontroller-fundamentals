
# Block 5 — Register Architecture

## 1. Overview

Register architecture describes how registers are organized, addressed, and accessed inside a microcontroller.

Registers provide the interface between the CPU and peripheral hardware. Firmware uses registers to configure peripherals, control hardware operations, transfer data, and monitor peripheral status.

## 2. Why Registers Are Needed

The CPU needs a mechanism to communicate with internal peripherals.

Registers provide this mechanism by allowing firmware to:
- Configure peripheral operating modes.
- Control hardware operations.
- Read and write peripheral data.
- Monitor peripheral status.

## 3. Memory-Mapped Registers

In STM32, peripheral registers are assigned specific addresses within the MCU address space.

The CPU accesses these registers using memory read and write operations.

Unlike ordinary RAM, peripheral registers are connected to hardware and their operations can affect peripheral behaviour.

## 4. Register Addressing

Each peripheral has a base address, and individual registers are located at specific offsets.

Register Address = Peripheral Base Address + Register Offset

- Base Address: Starting address assigned to a peripheral.
- Offset: Distance of a particular register from the peripheral base address.

## 5. Register Structure

A register consists of individual bits that represent configuration settings, control conditions, data, or status information.

- Register: Storage location used to interact with hardware.
- Bit: Smallest unit of information (0 or 1).
- Bit Field: One or more bits representing a particular setting.

Many STM32 peripheral registers are 32 bits wide.

## 6. Register Categories

| Register Category | Purpose |
|---|---|
| Configuration Registers | Configure peripheral operation |
| Control Registers | Start, stop, or control operations |
| Data Registers | Store or transfer data |
| Status Registers | Indicate peripheral conditions |

## 7. CPU and Hardware Interaction

Register access follows this general sequence:

1. CPU generates a read or write request.
2. The request travels through the internal bus system.
3. The register is selected using its address.
4. The register is read or updated.
5. Peripheral hardware responds to the operation.

For reading:

Peripheral Hardware → Status Register → CPU → Firmware

For writing:

Firmware → CPU → Register → Peripheral Hardware

## 8. STM32 GPIO Register Example

Consider an STM32F4 GPIOA peripheral.

Important registers:

| Register | Function |
|---|---|
| GPIOA_MODER | Configures GPIO pin operating modes |
| GPIOA_ODR | Controls GPIO output levels |

Each GPIO pin uses two bits in GPIOx_MODER.

For STM32F4:

| Bit Value | Operating Mode |
|---|---|
| 00 | Input |
| 01 | General-purpose output |
| 10 | Alternate function |
| 11 | Analog |

For PA5:

- MODER bits: 11:10
- Configuration for output: 01
- ODR bit: 5
- ODR value 1: Output HIGH
- ODR value 0: Output LOW

## 9. Register-Level Programming

Register-level programming involves directly accessing peripheral registers through their addresses or device-defined register structures.

Bit masking is used to modify specific register fields while preserving unrelated bits.

Important operations:

- Set a bit: `REG |= (1U << n);`
- Clear a bit: `REG &= ~(1U << n);`
- Toggle a bit: `REG ^= (1U << n);`
- Read a bit: `(REG >> n) & 1U`

## 10. Engineering Considerations

- Understand a register's purpose before modifying it.
- Modify only the required bits whenever possible.
- Preserve unrelated configuration fields.
- Follow the MCU reference manual for register addresses and bit definitions.
- Consider peripheral clock and access requirements.
- Remember that writing a peripheral register can directly change hardware behaviour.

## 11. Key Takeaways

1. Registers provide the interface between firmware and hardware.
2. Peripheral registers are memory-mapped in STM32.
3. Register addresses are determined using base addresses and offsets.
4. Bits and fields represent individual hardware settings.
5. Reading registers allows firmware to monitor peripheral conditions.
6. Writing registers allows firmware to configure and control peripherals.
7. Bit masking helps modify specific fields without unintentionally changing others.

## 12. Reference Code

See `register_architecture.c` for an STM32F4 GPIO register-access example.

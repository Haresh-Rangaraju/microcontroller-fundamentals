# Memory Organisation — STM32

## 1. Overview

Memory organisation refers to how memory is structured and allocated inside a microcontroller to store program instructions, runtime data and peripheral control information.

An STM32 microcontroller uses different memory regions for different purposes.

### Main Memory Regions

| Memory | Type | Purpose |
|---|---|---|
| Flash | Non-volatile | Stores application firmware and constants |
| SRAM | Volatile | Stores runtime data, stack and heap |
| Peripheral Memory | Memory-mapped I/O | Provides access to peripheral registers |
| System Memory | Non-volatile | Contains factory-programmed system bootloader |

## 2. STM32 Memory Map

A memory map defines how different memory regions are arranged within the processor's address space.

Common STM32 Cortex-M address conventions:

| Address | Memory Region |
|---|---|
| `0x00000000` | Code region / boot memory mapping |
| `0x08000000` | Main Flash |
| `0x20000000` | SRAM |
| `0x40000000` | Peripheral region |
| `0xE0000000` | Private Peripheral Bus / system control region |

Actual memory sizes and boundaries depend on the STM32 device.

## 3. Flash Memory

- Non-volatile memory.
- Retains information without power.
- Stores application firmware and program instructions.
- Stores read-only constants.
- CPU fetches instructions from Flash during execution.

## 4. SRAM

- Volatile memory.
- Loses its contents when power is disconnected.
- Stores runtime variables and temporary data.
- Provides memory for stack and heap.

## 5. Stack and Heap

### Stack

- Used for function-related temporary storage.
- Stores local variables, return information and saved processor context.
- Follows Last In, First Out (LIFO).
- Normally grows towards lower addresses in Cortex-M processors.

### Heap

- Used for dynamic memory allocation.
- Memory is requested during program execution.
- Commonly accessed through `malloc()` and released using `free()`.
- Can cause fragmentation and unpredictable memory usage.

Dynamic allocation is often restricted in critical embedded firmware.

## 6. Memory Sections

| Section | Purpose |
|---|---|
| `.text` | Program instructions |
| `.rodata` | Read-only constants |
| `.data` | Initialized global and static variables |
| `.bss` | Uninitialized or zero-initialized global and static variables |
| Stack | Function execution storage |
| Heap | Dynamic memory allocation |

### Startup Initialisation

- The initial values of `.data` are typically stored in Flash and copied into SRAM during startup.
- The `.bss` section is initialized to zero during startup.
- The linker determines memory placement.
- Startup code performs the required initialization.

## 7. Memory-Mapped I/O

Memory-mapped I/O allows the CPU to access peripheral hardware through specific memory addresses.

Peripheral registers are assigned addresses within the microcontroller's memory map.

Examples:

- GPIO registers
- UART registers
- SPI registers
- I2C registers
- Timer registers
- ADC registers

### GPIO Output Data Register (ODR)

The GPIO ODR controls the output state of GPIO pins.

For a typical STM32 GPIO port:

- Each relevant ODR bit corresponds to a GPIO pin.
- Writing `1` sets the corresponding output high.
- Writing `0` clears the corresponding output low.

Writing to ODR changes the hardware register and consequently affects the physical GPIO output.

## 8. Little-Endian Byte Ordering

STM32 Cortex-M processors use little-endian byte ordering.

The least significant byte (LSB) is stored at the lowest memory address.

Example:

32-bit value: `0x12345678`

| Memory Address | Byte |
|---|---|
| Lowest | `0x78` |
| Next | `0x56` |
| Next | `0x34` |
| Highest | `0x12` |

## 9. CPU and Memory Interaction

During firmware execution:

1. CPU fetches instructions from Flash.
2. CPU reads and writes runtime data in SRAM.
3. Stack stores function-related execution information.
4. Heap provides dynamic memory when requested.
5. CPU accesses peripheral registers through memory-mapped addresses.
6. Peripheral hardware performs the requested operation.

## 10. Automotive Embedded Relevance

Memory organisation is important in automotive ECUs because firmware must operate reliably within limited memory resources.

Engineers must carefully allocate:

- Flash for application firmware.
- SRAM for runtime variables and communication buffers.
- Stack for function execution.
- Peripheral address space for hardware control.

Incorrect memory allocation can result in stack overflow, memory corruption, unexpected behaviour or system failure.

## 11. Key Takeaways

- Flash stores firmware and retains information without power.
- SRAM stores runtime data.
- Stack manages function-related temporary storage.
- Heap supports dynamic memory allocation.
- Memory maps define address regions.
- `.data` and `.bss` are initialized during startup.
- Memory-mapped I/O connects CPU operations with peripheral hardware.
- Little-endian stores the least significant byte at the lowest address.

---

**Block:** 4 — Memory Organisation  
**Phase:** Phase 2 — Embedded Engineering Depth  
**Repository:** microcontroller-fundamentals

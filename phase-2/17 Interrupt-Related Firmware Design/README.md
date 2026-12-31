# Block 17 — Interrupt-Related Firmware Design

## Objective
Understand how to design reliable interrupt-based firmware using ISR structure, deferred processing, shared variables and STM32 interrupt handling.

## 1. Interrupt-Related Firmware Design

Interrupt-related firmware design determines how firmware responds to hardware or software interrupts while maintaining normal program execution.

An Interrupt Service Routine (ISR) executes when an eligible interrupt occurs.

Main design principles:
- Keep ISRs short.
- Perform only immediate operations inside the ISR.
- Use deferred processing for time-consuming operations.
- Handle shared data carefully.
- Avoid race conditions.

## 2. Interrupt Handling Sequence

1. Hardware event occurs.
2. EXTI detects the configured external signal event.
3. An interrupt request is generated.
4. NVIC manages the interrupt request.
5. CPU temporarily suspends normal execution.
6. ISR executes.
7. Interrupt-pending condition is cleared.
8. CPU resumes normal execution.

## 3. Important Firmware Design Concepts

### Short ISR
An ISR should perform minimum necessary operations and return quickly.

Long ISRs can increase interrupt latency and delay other interrupt servicing.

### Deferred Processing
Time-consuming operations are performed outside the ISR.

Typical sequence:
- ISR detects the event.
- ISR sets a flag.
- Main program checks the flag.
- Main program performs the remaining processing.

### Shared Data and Volatile
Variables shared between an ISR and the main program should be handled carefully.

The `volatile` keyword prevents the compiler from assuming that a variable remains unchanged between accesses.

However, volatile does not guarantee atomicity or prevent race conditions.

### Race Conditions
A race condition occurs when the result of an operation depends on the timing or order of execution between the ISR and main program.

Critical sections can protect shared-data operations when necessary.

### Interrupt Priority
NVIC manages interrupt priorities.

On Cortex-M, a lower numerical priority value represents a higher interrupt priority.

A higher-priority interrupt can preempt a lower-priority ISR when permitted.

## 4. STM32 Interrupt Components

| Component | Responsibility |
|---|---|
| EXTI | Detects configured external signal events and generates interrupt requests. |
| NVIC | Manages interrupt enabling, pending states and priorities. |
| CPU | Executes the corresponding ISR. |

### Important EXTI Registers

| Register | Function |
|---|---|
| EXTI_IMR | Enables or masks interrupt requests. |
| EXTI_RTSR | Configures rising-edge detection. |
| EXTI_FTSR | Configures falling-edge detection. |
| EXTI_PR | Indicates and clears pending interrupt conditions. |

**Important:** EXTI pending bits use write-one-to-clear behaviour.

## 5. Practical Embedded Example

### Sensor Data-Ready Interrupt

A sensor generates an interrupt whenever new data becomes available.

Firmware response:

1. ISR acknowledges the interrupt.
2. ISR sets a shared event flag.
3. Main program detects the flag.
4. Main program reads and processes sensor data.

This approach avoids performing lengthy sensor processing inside the ISR.

## 6. Engineering Considerations

| Design Decision | Reason |
|---|---|
| Short ISR | Reduces interrupt execution time. |
| Deferred processing | Keeps time-consuming operations outside the ISR. |
| Volatile variables | Prevents inappropriate compiler assumptions about shared variables. |
| Critical sections | Protects operations that must not be interrupted. |
| Correct interrupt clearing | Prevents an uncleared pending condition from repeatedly triggering handling. |
| Interrupt priorities | Supports appropriate servicing of time-critical events. |

## 7. Key Takeaways

- ISR handles immediate interrupt-related operations.
- Deferred processing moves remaining work to the main program.
- Volatile does not guarantee atomic access.
- Shared data requires careful synchronization.
- EXTI detects external events.
- NVIC manages interrupt requests and priorities.
- CPU executes the ISR and resumes normal execution afterward.

## 8. Source Code

`interrupt_firmware.c` demonstrates:
- STM32 EXTI interrupt handling.
- Interrupt-pending flag clearing.
- Shared volatile event flag.
- Deferred processing.
- Critical-section-based flag access.


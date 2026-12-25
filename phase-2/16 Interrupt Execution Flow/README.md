# Block 16 — Interrupt Execution Flow

## 1. Introduction

Interrupt execution flow is the sequence of operations through which a microcontroller detects an interrupt request, transfers CPU execution to the corresponding Interrupt Service Routine (ISR), handles the event, and resumes the interrupted program.

An interrupt allows the CPU to respond to hardware events without continuously checking peripheral status.

## 2. Why Interrupts Are Needed

Without interrupts, the CPU may need to continuously poll peripherals to identify events.

Interrupts provide event-driven processing:

- Reduce unnecessary continuous polling.
- Allow the CPU to respond to hardware events.
- Improve system responsiveness.
- Support efficient peripheral event handling.

## 3. Interrupt Execution Flow

The execution sequence in an STM32 Cortex-M microcontroller is:

1. **Normal execution:** CPU executes the main program.
2. **Peripheral event:** A hardware event occurs inside a peripheral.
3. **Interrupt request:** The peripheral generates an interrupt request if the relevant interrupt source is enabled.
4. **NVIC handling:** NVIC checks interrupt enable, priority and masking conditions.
5. **Context saving:** CPU suspends the current execution and automatically saves the essential processor context onto the stack.
6. **ISR selection:** Processor obtains the corresponding handler address from the interrupt vector table.
7. **ISR execution:** CPU executes the corresponding Interrupt Service Routine.
8. **Interrupt handling:** ISR processes the event and clears the required peripheral interrupt flag.
9. **Exception return:** Processor restores the saved context and resumes the interrupted program.

### Execution Flow

```text
Main Program
     |
     v
Peripheral Event
     |
     v
Interrupt Request
     |
     v
NVIC Handling
     |
     v
CPU Accepts Interrupt
     |
     v
Automatic Context Saving
     |
     v
Vector Table Lookup
     |
     v
ISR Execution
     |
     v
Clear Peripheral Interrupt Flag
     |
     v
Exception Return
     |
     v
Context Restoration
     |
     v
Main Program Resumes
```

## 4. Important Internal Concepts

### 4.1 Interrupt Vector Table

The interrupt vector table is a memory structure containing addresses of exception and interrupt handlers.

The processor uses the corresponding vector-table entry to locate the ISR.

### 4.2 NVIC — Nested Vectored Interrupt Controller

NVIC manages interrupts in ARM Cortex-M microcontrollers.

Its responsibilities include:

- Enabling and disabling interrupts.
- Managing interrupt priorities.
- Tracking pending and active states.
- Signalling eligible interrupts to the CPU.

Important NVIC register groups:

| Register | Purpose |
|---|---|
| ISER | Interrupt Set-Enable Register |
| ICER | Interrupt Clear-Enable Register |
| ISPR | Interrupt Set-Pending Register |
| ICPR | Interrupt Clear-Pending Register |
| IPR | Interrupt Priority Register |

### 4.3 Pending and Active States

- **Pending:** Interrupt request has been registered but has not started executing.
- **Active:** Processor is currently executing the corresponding ISR.

An interrupt can remain pending when it cannot execute immediately.

### 4.4 Automatic Context Saving

Before executing an ISR, the Cortex-M processor automatically saves essential processor registers onto the stack.

The automatically stacked registers are:

- R0–R3
- R12
- LR
- PC
- xPSR

This process is called automatic exception stacking.

After ISR completion, the processor restores the saved context through exception return.

### 4.5 Interrupt Priority

NVIC supports interrupt prioritization.

A higher-priority interrupt can pre-empt a lower-priority interrupt when the processor's priority and masking conditions permit it.

In Cortex-M, a numerically smaller priority value represents a higher priority.

Example:

| Interrupt | Priority |
|---|---:|
| Timer | 5 |
| External GPIO | 2 |

The external GPIO interrupt has higher priority.

## 5. MCU / Hardware Relationship

Interrupt execution involves three main components:

| Component | Responsibility |
|---|---|
| Peripheral | Detects hardware event and generates interrupt request |
| NVIC | Manages interrupt enable, pending state and priority |
| CPU | Saves context, executes ISR and restores context |

Overall relationship:

**Hardware Event → Peripheral → NVIC → CPU → ISR**

## 6. Practical Example — STM32 Timer Interrupt

Consider an STM32 timer configured to generate periodic interrupts.

When the timer reaches its update condition:

1. Timer update event occurs.
2. Update interrupt flag is set.
3. Timer generates an interrupt request.
4. NVIC manages the request.
5. CPU suspends the main program.
6. CPU executes `TIM2_IRQHandler()`.
7. ISR handles the event and clears the update flag.
8. CPU restores the previous execution context and resumes the main program.

### Simplified Register-Level ISR

```c
void TIM2_IRQHandler(void)
{
    if (TIM2->SR & TIM_SR_UIF)
    {
        TIM2->SR &= ~TIM_SR_UIF;

        // Handle timer event
    }
}
```

**Register understanding:**

- `TIM2->SR`: Timer status register.
- `TIM_SR_UIF`: Timer update interrupt flag.
- The condition checks whether the update flag is set.
- The clearing operation clears the update flag.
- Remaining code handles the timer event.

Note: This is an illustrative ISR, not a complete timer configuration. The exact flag-clearing operation must follow the relevant STM32 reference manual.

## 7. Engineering Considerations

- **Context preservation:** CPU registers must be saved to resume the interrupted program correctly.
- **Vector table:** Provides the correct ISR address for each interrupt.
- **NVIC:** Manages multiple interrupt sources and their priorities.
- **Flag clearing:** Peripheral interrupt flags must be handled correctly to prevent repeated interrupt requests.
- **ISR execution time:** ISRs should be short to minimize delays to the main program and other interrupts.

## 8. Automotive Relevance

Interrupt execution is used in automotive ECUs for:

- Sensor event handling.
- Timer-based operations.
- Communication peripheral events.
- Hardware fault notifications.

It allows an ECU to respond to hardware events efficiently without continuously polling every peripheral.

## 9. Key Points

1. Peripheral detects the event and generates an interrupt request.
2. NVIC manages interrupt enable, priority and pending states.
3. Cortex-M automatically saves essential processor context.
4. Vector table identifies the corresponding ISR.
5. ISR handles the interrupt event.
6. Exception return restores the previous execution context.
7. Main program resumes from its interrupted execution state.

## 10. Interview Questions

**Q1. Explain the complete interrupt execution flow in STM32.**

A peripheral generates an interrupt request after detecting an event. NVIC manages the request and the CPU accepts it when eligible. The processor automatically saves its context, obtains the ISR address from the vector table and executes the ISR. After handling the event and clearing the required peripheral flag, the processor restores its context and resumes the interrupted program.

**Q2. What is the role of NVIC?**

NVIC manages interrupts in Cortex-M microcontrollers. It handles interrupt enabling, disabling, prioritization, pending states and signalling eligible interrupts to the CPU.

**Q3. Why does the processor save its context before executing an ISR?**

To preserve the interrupted program's execution state. The processor automatically saves R0–R3, R12, LR, PC and xPSR onto the stack so that the previous execution can be restored after ISR completion.

**Q4. What is the difference between pending and active interrupt states?**

Pending means an interrupt request has been registered but has not started executing. Active means the processor is currently executing the corresponding ISR.

**Q5. What happens if an ISR takes too long or the peripheral interrupt flag is not cleared?**

A long ISR delays the main program and may increase the response time of other interrupts. An uncleared peripheral interrupt flag may cause repeated interrupt requests and repeated ISR execution.

---

**Block:** 16 — Interrupt Execution Flow  
**Phase:** 2 — Embedded Engineering Depth  
**Repository:** microcontroller-fundamentals  
**Documentation:** Phase 2

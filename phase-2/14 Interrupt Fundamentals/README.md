# Block 14 — Interrupt Fundamentals

## 1. Objective

Understand how interrupts work in an STM32 microcontroller, how hardware events request CPU attention, and how the CPU handles interrupts through the NVIC and Interrupt Service Routines (ISRs).

## 2. What is an Interrupt?

An interrupt is a hardware or software signal that temporarily suspends normal CPU execution to handle a specific event.

The function executed to handle the interrupt is called an Interrupt Service Routine (ISR) or Interrupt Handler.

After handling the event, the CPU resumes its previously interrupted execution.

## 3. Why Interrupts Are Needed

Without interrupts, the CPU may need to continuously check peripherals for events. This approach is called polling.

Interrupts allow the CPU to:

- Respond to hardware events when they occur.
- Avoid unnecessary continuous checking.
- Improve CPU execution efficiency.
- Handle multiple peripheral events.
- Support event-driven embedded systems.

## 4. Internal Working of Interrupts

The interrupt handling sequence:

1. CPU executes the normal program.
2. A hardware or software event occurs.
3. The peripheral generates an interrupt request.
4. NVIC manages the interrupt request.
5. CPU accepts the interrupt and saves its execution context.
6. The corresponding ISR executes.
7. CPU restores the saved context.
8. Normal program execution resumes.

### Cortex-M Context Saving

On ARM Cortex-M processors, hardware automatically saves important processor context when entering an exception.

The automatically stacked registers include:

- R0–R3
- R12
- LR
- PC
- xPSR

The processor restores the context when returning from the interrupt.

## 5. Important Internal Concepts

### 5.1 Interrupt Service Routine (ISR)

An ISR is a function executed when its corresponding interrupt is accepted by the processor.

Important characteristics:

- Executes in interrupt context.
- Temporarily interrupts normal program execution.
- Should execute as quickly as possible.
- Should avoid unnecessary processing and blocking operations.

### 5.2 Interrupt Vector Table

The Interrupt Vector Table contains addresses of exception and interrupt handler functions.

The processor uses the corresponding vector-table entry to identify which handler to execute.

It contains the initial stack pointer information, processor exception handlers and peripheral interrupt handlers.

### 5.3 NVIC — Nested Vectored Interrupt Controller

NVIC is integrated into ARM Cortex-M processors.

Its responsibilities include:

- Enabling and disabling interrupts.
- Managing pending interrupt requests.
- Configuring interrupt priorities.
- Supporting interrupt nesting.

### 5.4 Important Interrupt States

| State | Meaning |
|---|---|
| Enabled | Interrupt is permitted to be serviced. |
| Pending | Interrupt request is waiting for service. |
| Active | Corresponding interrupt handler is executing. |

### 5.5 Interrupt Priority

Interrupt priority determines the relative urgency of interrupt requests.

In ARM Cortex-M:

- Lower numerical value = Higher priority.
- Higher numerical value = Lower priority.

For example, priority 0 has higher priority than priority 2.

### 5.6 Interrupt Nesting

A higher-priority interrupt can interrupt the execution of a lower-priority ISR if the processor's interrupt configuration permits it.

This is called interrupt nesting.

## 6. STM32 NVIC Registers

| Register | Purpose |
|---|---|
| ISER | Interrupt Set-Enable Register |
| ICER | Interrupt Clear-Enable Register |
| ISPR | Interrupt Set-Pending Register |
| ICPR | Interrupt Clear-Pending Register |
| IPR | Interrupt Priority Register |

**ISER:** Enables the corresponding interrupt by setting its enable bit.

**ICER:** Disables the corresponding interrupt by setting its disable bit.

**ISPR:** Sets an interrupt as pending.

**ICPR:** Clears the pending state of an interrupt.

**IPR:** Configures interrupt priority.

These registers belong to the NVIC, not to the GPIO peripheral.

For GPIO external interrupts, the GPIO/EXTI configuration detects the pin event and generates the interrupt request. NVIC manages the corresponding interrupt.

## 7. Practical Embedded Example — Button Interrupt

Consider an STM32 microcontroller connected to a push button.

Requirement: Detect a button press and turn ON an LED.

### Polling Approach

```c
while (1)
{
    if (button_pressed())
    {
        LED_ON();
    }
}
```

The CPU continuously checks the button.

### Interrupt Approach

The GPIO/EXTI hardware detects the configured pin transition and generates an interrupt request.

The ISR handles the event.

```c
volatile uint8_t button_event = 0;

void EXTI_Handler(void)
{
    button_event = 1;
}
```

The main program processes the event:

```c
while (1)
{
    if (button_event)
    {
        button_event = 0;
        LED_ON();
    }
}
```

Note: This is conceptual code. The actual STM32 interrupt handler name depends on the selected EXTI line and interrupt vector. Complete GPIO/EXTI initialization and interrupt-flag clearing are not included.

### Why Use a Flag?

The ISR performs only the essential immediate operation.

The main program handles the remaining processing.

This keeps the ISR short and reduces the time spent inside interrupt context.

## 8. Engineering Considerations

### Why Should an ISR Be Short?

A long ISR delays normal program execution and can affect the response time of other interrupts.

### Why Use volatile?

A variable shared between an ISR and the main program can change independently of normal program execution.

The `volatile` keyword prevents the compiler from assuming that its value remains unchanged and optimizing away necessary accesses.

However, volatile does not guarantee atomicity or prevent race conditions.

### What Happens When an Interrupt Is Disabled?

The NVIC will not service that interrupt while it is disabled. A request may remain pending depending on the interrupt source and configuration.

### Why Are Priorities Important?

Priorities allow more urgent events to receive CPU attention before less urgent events.

## 9. Automotive Relevance

Interrupts are fundamental to automotive ECU firmware.

Examples:

- Sensor hardware events.
- Timer-triggered periodic operations.
- Communication peripheral events.
- Hardware fault notifications.

For example, an ECU can use timer interrupts to trigger periodic software activities instead of continuously checking the timer inside the main loop.

## 10. Key Takeaways

1. Interrupts temporarily suspend normal CPU execution to handle events.
2. ISR stands for Interrupt Service Routine.
3. NVIC manages interrupts in ARM Cortex-M processors.
4. Interrupt Vector Table identifies the corresponding handler.
5. Lower numerical priority means higher priority.
6. Higher-priority interrupts can pre-empt lower-priority ISRs.
7. ISER, ICER, ISPR, ICPR and IPR manage NVIC interrupt configuration and state.
8. ISRs should be short and efficient.
9. Volatile is important for variables shared between ISR and normal code, but does not guarantee atomicity.

---

## Interview Questions

### Q1. What is an interrupt, and why is it needed in an embedded system?

An interrupt temporarily suspends normal CPU execution to handle a particular event. It avoids continuous polling and allows the CPU to respond when hardware events occur.

### Q2. Explain the internal working of an interrupt in STM32.

A peripheral generates an interrupt request when an event occurs. NVIC manages the request. The processor accepts the interrupt, saves its context, executes the corresponding ISR using the interrupt vector table, restores its context and resumes normal execution.

### Q3. What is NVIC, and what are its responsibilities?

NVIC stands for Nested Vectored Interrupt Controller. It manages external interrupts in ARM Cortex-M processors, including interrupt enabling, disabling, pending states, priorities and interrupt nesting.

### Q4. What is interrupt priority, and how does interrupt nesting work?

Interrupt priority determines the relative urgency of interrupts. A lower numerical value represents a higher priority. A higher-priority interrupt can pre-empt a lower-priority ISR when the processor configuration permits it. This is called interrupt nesting.

### Q5. Why should an ISR be short, and why is volatile important?

An ISR should be short to reduce delays to normal program execution and other interrupts. Volatile tells the compiler that a variable may change unexpectedly, such as through an ISR, and prevents inappropriate optimization of accesses. It does not guarantee atomicity.

---

**Block:** 14 — Interrupt Fundamentals  
**Phase:** 2 — Embedded Engineering Depth  
**Repository:** microcontroller-fundamentals  
**Folder:** phase-2

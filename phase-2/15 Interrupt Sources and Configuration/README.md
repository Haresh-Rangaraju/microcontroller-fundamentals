# Block 15 — Interrupt Sources and Configuration

## 1. Introduction

An **interrupt** is a mechanism through which hardware or software requests the CPU to temporarily suspend normal execution and handle an important event.

An **interrupt source** is the hardware or software component that generates the interrupt request.

Interrupts allow the microcontroller to respond to events without continuously checking hardware conditions through polling.

### Why Interrupts Are Needed

- Avoid continuous polling.
- Improve CPU efficiency.
- Provide timely responses to hardware events.
- Allow multiple peripherals to request CPU attention.

## 2. Interrupt Sources in STM32

Common interrupt sources include:

| Source | Example |
|---|---|
| External interrupt | GPIO pin detects a rising/falling edge |
| Timer interrupt | Timer update event |
| UART interrupt | Data received |
| ADC interrupt | Conversion completed |
| System exception | SysTick or processor fault |

Each source generates an interrupt request when its corresponding event occurs and the required configuration is enabled.

## 3. Interrupt Working Sequence

1. A hardware or software event occurs.
2. The peripheral detects the event.
3. An interrupt request is generated.
4. NVIC receives and manages the request.
5. CPU accepts the interrupt when eligible.
6. CPU temporarily suspends normal execution.
7. The corresponding Interrupt Service Routine (ISR) executes.
8. The interrupt is acknowledged and its pending flag is cleared where required.
9. CPU resumes the interrupted program.

## 4. Important Concepts

### 4.1 Interrupt Service Routine (ISR)

An ISR is a function executed when its corresponding interrupt is accepted by the CPU.

Example:

`EXTI0_IRQHandler()`

Important characteristics:
- Handles the corresponding interrupt event.
- Should execute quickly.
- Should avoid unnecessary processing.
- Must handle interrupt flags correctly.

### 4.2 Interrupt Enable

Interrupt operation requires the appropriate enabling mechanisms.

For an STM32 external interrupt:

- EXTI must allow the interrupt request.
- NVIC must enable the corresponding interrupt.

Enabling only one of these is insufficient for normal interrupt delivery.

### 4.3 Interrupt Priority

NVIC manages interrupt priorities.

For ARM Cortex-M:

- Lower numerical value = Higher priority.
- Higher numerical value = Lower priority.

Priority determines the relative urgency of interrupt handling.

### 4.4 Pending Interrupt

A pending interrupt indicates that an interrupt request has been registered but has not yet been serviced.

NVIC maintains pending status for interrupts.

## 5. STM32 Interrupt Architecture

The external interrupt handling path is:

**GPIO Pin → SYSCFG → EXTI → NVIC → CPU → ISR**

### 5.1 EXTI — External Interrupt/Event Controller

EXTI detects configured external signal transitions and generates interrupt requests.

Important registers:

| Register | Function |
|---|---|
| EXTI_IMR | Enables/unmasks interrupt requests |
| EXTI_RTSR | Selects rising-edge detection |
| EXTI_FTSR | Selects falling-edge detection |
| EXTI_PR | Indicates pending EXTI events |

Important operations:

- Set EXTI_IMR bit: Unmask the interrupt request.
- Set EXTI_RTSR bit: Enable rising-edge detection.
- Set EXTI_FTSR bit: Enable falling-edge detection.
- Clear EXTI_PR pending bit: Write 1 to the corresponding bit (W1C).

### 5.2 NVIC — Nested Vectored Interrupt Controller

NVIC manages interrupt delivery to the CPU.

Important register groups:

| Register | Function |
|---|---|
| NVIC_ISER | Interrupt Set-Enable |
| NVIC_ICER | Interrupt Clear-Enable |
| NVIC_ISPR | Interrupt Set-Pending |
| NVIC_ICPR | Interrupt Clear-Pending |
| NVIC_IPR | Interrupt Priority |

### 5.3 SYSCFG — GPIO-to-EXTI Mapping

SYSCFG configures which GPIO port is connected to an EXTI line.

Example:

- PA0 → EXTI0
- PB0 → EXTI0
- PC0 → EXTI0

Only one GPIO port can be selected for a particular EXTI line at a time.

The mapping is configured using SYSCFG_EXTICR registers.

## 6. External GPIO Interrupt Configuration

Example: Button connected to PA0 of STM32F446RE.

Configuration sequence:

1. Configure PA0 as GPIO input.
2. Enable the SYSCFG peripheral clock.
3. Map Port A to EXTI line 0.
4. Select rising-edge detection using EXTI_RTSR.
5. Unmask EXTI line 0 using EXTI_IMR.
6. Enable EXTI0_IRQn in NVIC.
7. Handle the event inside EXTI0_IRQHandler().
8. Clear the pending flag.

### ISR Example

```c
void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & (1U << 0))
    {
        // Handle interrupt event

        EXTI->PR = (1U << 0);
    }
}
```

The pending flag is cleared by writing 1 to the corresponding EXTI_PR bit.

## 7. Engineering Considerations

- EXTI and NVIC perform different functions.
- Rising-edge and falling-edge selection depends on signal behaviour.
- Incorrect GPIO-to-EXTI mapping prevents the intended pin from generating the expected interrupt.
- Disabled EXTI or NVIC configuration prevents normal interrupt delivery.
- Pending flags must be acknowledged correctly.
- Long-running ISRs can delay other interrupt handling.
- Interrupt priority should reflect the relative urgency of events.

## 8. Automotive Relevance

Interrupts are used in automotive ECU firmware for:

- Sensor event notification.
- Communication peripheral data reception.
- Timer-based control operations.
- Hardware event handling.
- Peripheral error notifications.

They allow ECU firmware to respond to hardware events without continuously polling every peripheral.

## 9. Key Takeaways

1. Interrupts allow event-driven CPU operation.
2. Multiple hardware and software sources can generate interrupts.
3. ISR handles the accepted interrupt.
4. EXTI detects external signal transitions.
5. SYSCFG maps GPIO pins to EXTI lines.
6. NVIC manages interrupt enabling, priority and pending status.
7. Lower numerical priority values indicate higher priority.
8. STM32F4 EXTI pending flags use write-one-to-clear behaviour.
9. ISRs should execute quickly.

## Reference Platform

- Microcontroller: STM32F446RE
- Processor: ARM Cortex-M4
- Architecture: EXTI + NVIC
- Programming approach: Register-level Embedded C

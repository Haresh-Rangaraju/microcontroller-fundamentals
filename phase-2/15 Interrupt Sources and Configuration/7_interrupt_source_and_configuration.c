
#include "stm32f4xx.h"

volatile uint32_t button_event_count = 0;

void EXTI0_IRQHandler(void)
{
    if (EXTI->PR & (1U << 0))
    {
        // Handle button interrupt
        button_event_count++;

        // Clear EXTI line 0 pending flag
        EXTI->PR = (1U << 0);
    }
}

int main(void)
{
    // 1. Enable GPIOA clock
    RCC->AHB1ENR |= (1U << 0);

    // 2. Enable SYSCFG clock
    RCC->APB2ENR |= (1U << 14);

    // 3. Configure PA0 as input
    GPIOA->MODER &= ~(3U << 0);

    // Configure internal pull-down
    GPIOA->PUPDR &= ~(3U << 0);
    GPIOA->PUPDR |=  (2U << 0);

    // 4. Map PA0 to EXTI line 0
    SYSCFG->EXTICR[0] &= ~(0xFU << 0);

    // 5. Configure rising-edge detection
    EXTI->RTSR |= (1U << 0);

    // Disable falling-edge detection
    EXTI->FTSR &= ~(1U << 0);

    // 6. Clear any existing pending flag
    EXTI->PR = (1U << 0);

    // 7. Unmask EXTI line 0
    EXTI->IMR |= (1U << 0);

    // 8. Configure NVIC priority
    NVIC_SetPriority(EXTI0_IRQn, 2U);

    // 9. Enable EXTI0 interrupt in NVIC
    NVIC_EnableIRQ(EXTI0_IRQn);

    while (1)
    {
        // Main program continues execution
    }
}

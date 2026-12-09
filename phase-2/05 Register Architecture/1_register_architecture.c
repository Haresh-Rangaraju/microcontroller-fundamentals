
#include "stm32f4xx.h"

int main(void)
{
    // Enable GPIOA peripheral clock
    RCC->AHB1ENR |= (1U << 0);

    // Configure PA5 as general-purpose output
    // Clear MODER bits 11:10
    GPIOA->MODER &= ~(3U << 10);

    // Set MODER bits 11:10 to 01
    GPIOA->MODER |= (1U << 10);

    // Set PA5 output HIGH
    GPIOA->ODR |= (1U << 5);

    while (1)
    {
        // Maintain output state
    }
}

#include "stm32f446xx.h"

int main(void)
{
    // Enable GPIOA clock
    RCC->AHB1ENR |= (1U << 0);

    // Configure PA5 as output
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    // Set PA5 HIGH
    GPIOA->BSRR = (1U << 5);

    while (1)
    {

    }
}

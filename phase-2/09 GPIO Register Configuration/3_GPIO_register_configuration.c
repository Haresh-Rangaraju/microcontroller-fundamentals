
#include "stm32f446xx.h"

int main(void)
{
    // 1. Enable GPIOA peripheral clock
    RCC->AHB1ENR |= (1U << 0);

    // 2. Configure PA5 as general-purpose output
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    // 3. Configure push-pull output
    GPIOA->OTYPER &= ~(1U << 5);

    // 4. Configure low output speed
    GPIOA->OSPEEDR &= ~(3U << 10);

    // 5. Disable pull-up and pull-down
    GPIOA->PUPDR &= ~(3U << 10);

    // 6. Set PA5 HIGH (LED ON)
    GPIOA->BSRR = (1U << 5);

    while (1)
    {
    }
}

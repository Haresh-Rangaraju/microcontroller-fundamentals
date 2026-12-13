
#include "stm32f4xx.h"

void GPIO_PA5_Init(void)
{
    // 1. Enable GPIOA peripheral clock
    RCC->AHB1ENR |= (1U << 0);

    // 2. Configure PA5 as General Purpose Output
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    // 3. Configure Push-Pull output
    GPIOA->OTYPER &= ~(1U << 5);

    // 4. Configure Low output speed
    GPIOA->OSPEEDR &= ~(3U << 10);

    // 5. Disable Pull-up and Pull-down
    GPIOA->PUPDR &= ~(3U << 10);
}

int main(void)
{
    GPIO_PA5_Init();

    while (1)
    {
    }
}

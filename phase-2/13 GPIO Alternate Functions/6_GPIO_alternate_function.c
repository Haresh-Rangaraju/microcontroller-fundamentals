
#include "stm32f446xx.h"

// GPIO Alternate Function Initialization
void GPIO_PA2_USART2_TX_Init(void)
{
    // 1. Enable GPIOA clock
    RCC->AHB1ENR |= (1U << 0);

    // 2. Configure PA2 as Alternate Function mode
    GPIOA->MODER &= ~(3U << 4);
    GPIOA->MODER |=  (2U << 4);

    // 3. Select AF7 for PA2 (USART2_TX)
    GPIOA->AFR[0] &= ~(0xFU << 8);
    GPIOA->AFR[0] |=  (7U << 8);
}

int main(void)
{
    // Initialize GPIO Alternate Function
    GPIO_PA2_USART2_TX_Init();

    while (1)
    {
    }
}

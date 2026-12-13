
#include "stm32f4xx.h"

int main(void)
{
    // 1. Enable GPIOA peripheral clock
    RCC->AHB1ENR |= (1U << 0);

    // 2. Configure PA0 as input
    GPIOA->MODER &= ~(3U << 0);

    // 3. Enable pull-up for PA0
    GPIOA->PUPDR &= ~(3U << 0);
    GPIOA->PUPDR |=  (1U << 0);

    // 4. Configure PA5 as output
    GPIOA->MODER &= ~(3U << 10);
    GPIOA->MODER |=  (1U << 10);

    // 5. Configure PA5 as push-pull output
    GPIOA->OTYPER &= ~(1U << 5);

    // 6. Configure PA5 output speed as low
    GPIOA->OSPEEDR &= ~(3U << 10);

    while (1)
    {
        // 7. Read PA0 input state
        if ((GPIOA->IDR & (1U << 0)) == 0)
        {
            // Button pressed: LED ON
            GPIOA->BSRR = (1U << 5);
        }
        else
        {
            // Button released: LED OFF
            GPIOA->BSRR = (1U << 21);
        }
    }
}

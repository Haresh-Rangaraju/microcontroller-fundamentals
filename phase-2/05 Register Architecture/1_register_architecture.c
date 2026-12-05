
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    // Simulated GPIO registers
    uint32_t GPIO_MODER = 0;
    uint32_t GPIO_ODR = 0;

    // Configure PA5 as output
    GPIO_MODER &= ~(3U << 10);
    GPIO_MODER |=  (1U << 10);

    // Set PA5 output HIGH
    GPIO_ODR |= (1U << 5);

    printf("GPIO_MODER = 0x%08X\n", GPIO_MODER);
    printf("GPIO_ODR   = 0x%08X\n", GPIO_ODR);

    return 0;
}

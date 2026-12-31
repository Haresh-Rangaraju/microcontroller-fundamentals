
#include "stm32f4xx.h"
#include <stdint.h>

/* =====================================================
   SHARED VARIABLES
   ===================================================== */

/* Shared between ISR and main program */
volatile uint8_t sensor_event = 0U;

/* Used to observe deferred processing in debugger */
volatile uint32_t processed_event_count = 0U;


/* =====================================================
   FUNCTION DECLARATIONS
   ===================================================== */

static void GPIO_EXTI_Init(void);

static void read_sensor(void);

static void process_sensor_data(void);


/* =====================================================
   MAIN APPLICATION
   ===================================================== */

int main(void)
{
    /* Configure GPIO and external interrupt */
    GPIO_EXTI_Init();

    while (1)
    {
        uint8_t pending;

        /* Save previous interrupt state */
        uint32_t primask = __get_PRIMASK();

        /* Protect shared variable access */
        __disable_irq();

        pending = sensor_event;

        sensor_event = 0U;

        /* Restore previous interrupt state */
        __set_PRIMASK(primask);

        /* Deferred processing */
        if (pending)
        {
            read_sensor();

            process_sensor_data();
        }
    }
}


/* =====================================================
   INTERRUPT SERVICE ROUTINE
   ===================================================== */

void EXTI15_10_IRQHandler(void)
{
    /* Check whether EXTI line 13 is pending */
    if (EXTI->PR & (1U << 13U))
    {
        /* Clear EXTI13 pending flag */
        EXTI->PR = (1U << 13U);

        /* Notify main program */
        sensor_event = 1U;
    }
}


/* =====================================================
   GPIO AND EXTI CONFIGURATION
   ===================================================== */

static void GPIO_EXTI_Init(void)
{
    /* Enable GPIOC clock */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    /* Enable SYSCFG clock */
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;

    /* Ensure peripheral clock enable has taken effect */
    (void)RCC->AHB1ENR;
    (void)RCC->APB2ENR;

    /* Configure PC13 as input */
    GPIOC->MODER &= ~(3U << (13U * 2U));

    /* Disable internal pull-up and pull-down */
    GPIOC->PUPDR &= ~(3U << (13U * 2U));

    /* Map EXTI13 to GPIOC */
    SYSCFG->EXTICR[3] &= ~(0xFU << 4U);

    SYSCFG->EXTICR[3] |= (0x2U << 4U);

    /* Enable rising-edge detection */
    EXTI->RTSR |= (1U << 13U);

    /* Disable falling-edge detection */
    EXTI->FTSR &= ~(1U << 13U);

    /* Clear any previously pending EXTI13 interrupt */
    EXTI->PR = (1U << 13U);

    /* Unmask EXTI13 interrupt */
    EXTI->IMR |= (1U << 13U);

    /* Configure NVIC interrupt priority */
    NVIC_SetPriority(EXTI15_10_IRQn, 5U);

    /* Clear pending NVIC interrupt */
    NVIC_ClearPendingIRQ(EXTI15_10_IRQn);

    /* Enable EXTI15_10 interrupt in NVIC */
    NVIC_EnableIRQ(EXTI15_10_IRQn);
}


/* =====================================================
   SENSOR DATA ACQUISITION
   ===================================================== */

static void read_sensor(void)
{
    /*
       Sensor acquisition placeholder.

       Actual sensor communication is not implemented
       in this learning block.
    */
}


/* =====================================================
   DEFERRED SENSOR PROCESSING
   ===================================================== */

static void process_sensor_data(void)
{
    /* Count successfully processed events */
    processed_event_count++;
}

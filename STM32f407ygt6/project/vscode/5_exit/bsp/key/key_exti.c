#include "key_exti.h"
#include "exti.h"
#include "led.h"

EXTI_Init_TypeDef EXTI_Init_Stuct;

void key_exti_init(void)
{
    EXTI_Init_Stuct.EXTI_LINE = EXTI_LINE_0;
    EXTI_Init_Stuct.EXTI_POLARITY = EXTI_RISING;
    EXTI_Init_Stuct.EXTI_RESULT = EXTI_INTERRUPT;
    exit_init(&EXTI_Init_Stuct);
    /* Config GPIO */
    RCC->AHB1ENR |= (1U << 0);  // enable RCC_GPIOA
    GPIOA->MODER &= ~(3U << 0);
    GPIOA->OSPEEDR &= ~(3U << 0);
    GPIOA->OSPEEDR |= (1U << 0);
    GPIOA->PUPDR &= ~(3U << 0);
    GPIOA->PUPDR |= (2U << 0);

    exti_select_pin(EXTI_SELECT_PA, EXTI_LINE_0);
    /* enable EXTI_IRQn*/
    NVIC_EnableIRQ(EXTI0_IRQn);
    NVIC_SetPriority(EXTI0_IRQn, 10U);
}

void EXTI0_IRQHandler(void)
{
    EXTI->PR |= (1U << 0);
    led_1(1);
}
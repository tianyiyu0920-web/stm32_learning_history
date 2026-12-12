#include "exti.h"

void exit_init(EXTI_Init_TypeDef *exti_init)
{
    /* Configure Trigger_Edge */
    switch(exti_init->EXTI_POLARITY)
    {
        case EXTI_RISING:
            EXTI->RTSR |= (1 << exti_init->EXTI_LINE);
            break;
        case EXTI_FALLING:
            EXTI->FTSR |= (1 << exti_init->EXTI_LINE);
            break;
        case EXTI_BOTH_EDGE:
            EXTI->RTSR |= (1 << exti_init->EXTI_LINE);
            EXTI->FTSR |= (1 << exti_init->EXTI_LINE);
            break;
    }
    /* Configure EXTI Result */
    switch(exti_init->EXTI_RESULT)
    {
        case EXTI_INTERRUPT:
            EXTI->IMR |= (1U << exti_init->EXTI_LINE);
            break;
        case EXTI_EVENT:
            EXTI->EMR |= (1U << exti_init->EXTI_LINE);
            break;
        case EXTI_INTERRUPT_AND_EVENT:
            EXTI->IMR |= (1U << exti_init->EXTI_LINE);
            EXTI->EMR |= (1U << exti_init->EXTI_LINE);
            break;
    }
}

void exti_generat_soft(EXTI_Line_TypeDef exti_line)
{
    EXTI->SWIER |= (1U << exti_line);
    //EXTI->PR |= (1U << exti_line);
}

void exti_select_pin(EXTI_Select_TypeDef exti_pin, EXTI_Line_TypeDef exti_line)
{
    if(exti_line > 15)return;
    volatile uint32_t *reg = NULL;
    uint32_t shift = (exti_line % 4)*4;
    if(exti_line >= 0 && exti_line <= 3)reg = &(SYSCFG->EXTICR[0]);
    else if(exti_line >= 4 && exti_line <= 7)reg = &(SYSCFG->EXTICR[1]);
    else if(exti_line >= 8 && exti_line <= 11)reg = &(SYSCFG->EXTICR[2]);
    else if(exti_line >= 12 && exti_line <= 15)reg = &(SYSCFG->EXTICR[3]);
    *reg &= ~(exti_pin << shift);
    *reg |= (exti_line << shift);
}
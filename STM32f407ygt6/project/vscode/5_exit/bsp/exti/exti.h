#ifndef __BSP_EXIT_H
#define __BSP_EXIT_H
#include "main.h"

typedef enum
{
    EXTI_LINE_0 = 0,
    EXTI_LINE_1 = 1,
    EXTI_LINE_2 = 2,
    EXTI_LINE_3 = 3,
    EXTI_LINE_4 = 4,
    EXTI_LINE_5 = 5,
    EXTI_LINE_6 = 6,
    EXTI_LINE_7 = 7,
    EXTI_LINE_8 = 8,
    EXTI_LINE_9 = 9,
    EXTI_LINE_10 = 10,
    EXTI_LINE_11 = 11,
    EXTI_LINE_12 = 12,
    EXTI_LINE_13 = 13,
    EXTI_LINE_14 = 14,
    EXTI_LINE_15 = 15,
    EXTI_LINE_16 = 16,
    EXTI_LINE_17 = 17,
    EXTI_LINE_18 = 18,
    EXTI_LINE_19 = 19,
    EXTI_LINE_20 = 20,
    EXTI_LINE_21 = 21,
    EXTI_LINE_22 = 22,
    EXTI_LINE_23 = 23,
}EXTI_Line_TypeDef;

typedef enum
{
    EXTI_SELECT_PA = 0,
    EXTI_SELECT_PB = 1,
    EXTI_SELECT_PC = 2,
    EXTI_SELECT_PD = 3,
    EXTI_SELECT_PE = 4,
    EXTI_SELECT_PF = 5,
    EXTI_SELECT_PG = 6,
    EXTI_SELECT_PH = 7,
    EXTI_SELECT_PI = 8,
}EXTI_Select_TypeDef;

typedef enum
{
    EXTI_INTERRUPT = 0,
    EXTI_EVENT = 1,
    EXTI_INTERRUPT_AND_EVENT = 2,
}EXTI_Result_TypeDef;

typedef enum
{
    EXTI_RISING = 0,
    EXTI_FALLING = 1,
    EXTI_BOTH_EDGE = 2,
}EXTI_Polarity_TypeDef;

typedef struct
{
    EXTI_Line_TypeDef EXTI_LINE;
    EXTI_Result_TypeDef EXTI_RESULT;
    EXTI_Polarity_TypeDef EXTI_POLARITY;
}EXTI_Init_TypeDef;

void exit_init(EXTI_Init_TypeDef *exti_init);
void exti_select_pin(EXTI_Select_TypeDef exti_pin, EXTI_Line_TypeDef exti_line);

#endif

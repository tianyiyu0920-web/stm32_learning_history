#ifndef __BSP_LED_H
#define __BSP_LED_H
#include "main.h"

#define led_0(x)    GPIOF->BSRR = (1 << (9 + 16*(x)))
#define led_1(x)    GPIOF->BSRR = (1 << (10 + 16*(x)))

void led_init(void);

#endif

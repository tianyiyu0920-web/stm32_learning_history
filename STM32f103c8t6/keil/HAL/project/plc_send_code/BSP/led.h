#ifndef     _LED_H
#define     _LED_H
#include    "main.h"


#define     LED_PORT    GPIOB
#define     LED_PIN     GPIO_PIN_2


void LED_Init(void);
void LED_Toggle(void);

#endif

#ifndef     LED_H
#define     LED_H
#include    "main.h"


#define LED_0       GPIO_PIN_9
#define LED_1       GPIO_PIN_10


void led_Init(void);
void led_toggle(uint32_t Led_Number);

#endif

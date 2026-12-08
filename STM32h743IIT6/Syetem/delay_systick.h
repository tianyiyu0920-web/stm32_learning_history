#ifndef     _DELAY_H
#define     _DELAY_H
#include    "main.h"


extern uint32_t g_fac_us;


void delay_Init(uint32_t sysclk);
void delay_us(uint16_t nus);
void delay_ms(uint16_t nms);
    

#endif

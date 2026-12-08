#include        "delay.h"


uint32_t g_fac_us = 0;

void delay_Init(uint32_t sysclk)
{
    g_fac_us = sysclk;
}


void delay_us(uint16_t nus)
{
    uint32_t tick = nus*g_fac_us;
    uint32_t told, tnow, cnt = 0;
    uint32_t reload = SysTick->LOAD;
    told = SysTick->VAL;
    while(1)
    {
        tnow = SysTick->VAL;
        if(tnow < told)
        {
            cnt += told-tnow;
        }
        else if (tnow>told)
        {
            cnt += reload-tnow+told;
        }
        told = tnow;
        if(cnt>=tick)break;
    }
}


void delay_ms(uint16_t nms)
{
    while(nms--)
    {
        delay_us(1000);
    }
}
#ifndef __BSP_SYSTICK_H
#define __BSP_SYSTICK_H
#include "main.h"

typedef enum
{
    TICK_10HZ = 10U,
    TICK_100HZ = 100U,
    TICK_1KHZ = 1000U,
    TICK_DEFAULT = TICK_1KHZ,
}TICK_FREQ_TypeDef;

uint8_t systick_config(uint32_t tickpriority);
uint32_t get_tick(void);
void tick_delay_ms(uint32_t ms);

#endif

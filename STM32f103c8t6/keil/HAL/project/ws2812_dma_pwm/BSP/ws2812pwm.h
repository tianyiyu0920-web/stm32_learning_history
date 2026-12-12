#ifndef     _WS2812PWM_H
#define     _WS2812PWM_H
#include    "main.h"


void ws2812_PWM_Init();
void HAL_TIM_PWM_PilseFinisedCallback(TIM_HandleTypeDef *htim);
void DMA1_Channel5_IRQHandler(void);
void pixel_set_color(uint8_t num, uint8_t r, uint8_t g, uint8_t b);
void pixel_show();


extern uint16_t pixel_color_mem[240];
extern uint16_t pixel_bit_1;
extern uint16_t pixel_bit_0;
extern volatile uint8_t ws2812_dma_busy;

#endif

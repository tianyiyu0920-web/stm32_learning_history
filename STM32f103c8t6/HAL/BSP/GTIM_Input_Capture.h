#ifndef  _GTIM_IC_H
#define  _GTIM_IC_H
#include "main.h"


extern TIM_HandleTypeDef       TIM_Init_Handle;
extern volatile uint32_t flag;

void GTIM_Input_Capture_Init(uint16_t arr, uint16_t psc);
void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim);
void TIM2_IRQHandler();
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim);


#define  GTIM_Channel_1_PORT   GPIOA
#define  GTIM_Channel_1_PIN    GPIO_PIN_0







#endif

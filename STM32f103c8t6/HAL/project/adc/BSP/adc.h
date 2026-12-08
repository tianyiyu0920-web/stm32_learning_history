#ifndef     _ADC_H
#define     _ADC_H
#include   "main.h"


void adc_Init();
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc);
uint16_t adc_GetValue();

#endif

#include    "adc.h"


ADC_HandleTypeDef   hadc1;
ADC_ChannelConfTypeDef  adc_channel_16;
GPIO_InitTypeDef    GPIO_Init_Struct;
RCC_PeriphCLKInitTypeDef    adc_RCC_Init_Struct;
void adc_Init()
{
    hadc1.Instance= ADC1;
    hadc1.Init.DataAlign= ADC_DATAALIGN_RIGHT;
    hadc1.Init.ScanConvMode= ADC_SCAN_DISABLE;
    hadc1.Init.NbrOfConversion= 1;
    hadc1.Init.ContinuousConvMode= DISABLE;
    hadc1.Init.DiscontinuousConvMode= DISABLE;
    hadc1.Init.NbrOfDiscConversion= 0;
    hadc1.Init.ExternalTrigConv= ADC_SOFTWARE_START;
    
    HAL_ADC_Init(&hadc1);
    HAL_ADCEx_Calibration_Start(&hadc1);
    
    adc_channel_16.Channel= ADC_CHANNEL_16;
    adc_channel_16.Rank= ADC_REGULAR_RANK_1;
    adc_channel_16.SamplingTime= ADC_SAMPLETIME_239CYCLES_5;
    
    HAL_ADC_ConfigChannel(&hadc1, &adc_channel_16);
}


void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
    if(hadc->Instance==ADC1)
    {
//        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_ADC1_CLK_ENABLE();
        
//        GPIO_Init_Struct.Mode= GPIO_MODE_ANALOG;
//        GPIO_Init_Struct.Pin= GPIO_PIN_1;
//        HAL_GPIO_Init(GPIOA, &GPIO_Init_Struct);
        
        adc_RCC_Init_Struct.PeriphClockSelection= RCC_PERIPHCLK_ADC;
        adc_RCC_Init_Struct.AdcClockSelection= RCC_ADCPCLK2_DIV6;
        HAL_RCCEx_PeriphCLKConfig(&adc_RCC_Init_Struct);
    }
    
}


uint16_t adc_GetValue()
{
    HAL_ADC_Start(&hadc1);
    HAL_ADC_PollForConversion(&hadc1, 10);
    return HAL_ADC_GetValue(&hadc1);
}
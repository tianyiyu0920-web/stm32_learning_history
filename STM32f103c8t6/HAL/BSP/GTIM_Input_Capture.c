#include  "GTIM_Input_Capture.h"

TIM_HandleTypeDef       TIM_Init_Handle;

void GTIM_Input_Capture_Init(uint16_t arr, uint16_t psc)
{
    TIM_Init_Handle.Instance= TIM2;
    TIM_Init_Handle.Init.Prescaler= psc;
    TIM_Init_Handle.Init.Period= arr;
    TIM_Init_Handle.Init.CounterMode= TIM_COUNTERMODE_UP;
    HAL_TIM_IC_Init(&TIM_Init_Handle);
    
    
    TIM_IC_InitTypeDef      TIM_IC_Init;
        TIM_IC_Init.ICPolarity= TIM_ICPOLARITY_RISING;
        TIM_IC_Init.ICSelection= TIM_ICSELECTION_DIRECTTI;
        TIM_IC_Init.ICPrescaler= TIM_ICPSC_DIV1;
        TIM_IC_Init.ICFilter=0x0;
        HAL_TIM_IC_ConfigChannel(&TIM_Init_Handle, &TIM_IC_Init, TIM_CHANNEL_1);
    
    
    HAL_TIM_IC_Start_IT(&TIM_Init_Handle, TIM_CHANNEL_1);
    HAL_TIM_Base_Start_IT(&TIM_Init_Handle);
}


void HAL_TIM_IC_MspInit(TIM_HandleTypeDef *htim)
{
    if(htim->Instance== TIM2)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_AFIO_CLK_ENABLE();
        __HAL_RCC_TIM2_CLK_ENABLE();
        
        GPIO_InitTypeDef GPIO_Init;
        GPIO_Init.Mode= GPIO_MODE_AF_INPUT;
        GPIO_Init.Speed= GPIO_SPEED_FREQ_HIGH;
        GPIO_Init.Pull= GPIO_PULLDOWN;
        GPIO_Init.Pin= GTIM_Channel_1_PIN;
        
        HAL_GPIO_Init(GTIM_Channel_1_PORT, &GPIO_Init);
        
        
        HAL_NVIC_SetPriority(TIM2_IRQn, 4, 4);
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
    }
}


void TIM2_IRQHandler()
{
    HAL_TIM_IRQHandler(&TIM_Init_Handle);
}

volatile uint32_t flag=0;
uint8_t a=0;
uint8_t b=0;

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance== TIM2)
    {
        delay_ms(50);
        if((flag&0x00010000)== 0)
        {
            flag= flag|HAL_TIM_ReadCapturedValue(&TIM_Init_Handle, TIM_CHANNEL_1);
            flag|=0x00010000;
            OLED_WriteNumber(8,0,a);
            a++;
        }
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance== TIM2)
    {
        if((flag&0x00010000)== 0)
        {
            flag= flag+0x00020000;
            OLED_WriteNumber(8,1,b);
            b++;
        }
    }
}
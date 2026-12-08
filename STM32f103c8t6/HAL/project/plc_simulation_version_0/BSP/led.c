#include    "led.h"


GPIO_InitTypeDef    GPIO_LED_Init_Struct;


void LED_Init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    GPIO_LED_Init_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_LED_Init_Struct.Pin = LED_PIN;
    GPIO_LED_Init_Struct.Pull = GPIO_NOPULL;
    GPIO_LED_Init_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(LED_PORT, &GPIO_LED_Init_Struct);
}


void LED_Toggle(void)
{
    HAL_GPIO_TogglePin(LED_PORT, LED_PIN);
}
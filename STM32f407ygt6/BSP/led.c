#include    "led.h"


GPIO_InitTypeDef    GPIO_Led_Init;


void led_Init(void)
{
    __HAL_RCC_GPIOF_CLK_ENABLE();
    
    
    GPIO_Led_Init.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Led_Init.Pull = GPIO_NOPULL;
    GPIO_Led_Init.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_Led_Init.Alternate = 0;
    
    
    GPIO_Led_Init.Pin = GPIO_PIN_9;
    HAL_GPIO_Init(GPIOF, &GPIO_Led_Init);
    
    
    GPIO_Led_Init.Pin = GPIO_PIN_10;
    HAL_GPIO_Init(GPIOF, &GPIO_Led_Init);
}


void led_toggle(uint32_t Led_Number)
{
    HAL_GPIO_TogglePin(GPIOF, Led_Number);
}
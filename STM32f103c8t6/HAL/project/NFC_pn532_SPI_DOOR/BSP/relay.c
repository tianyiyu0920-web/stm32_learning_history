#include "relay.h"


GPIO_InitTypeDef    GPIO_Init_Struct;

void Relay_Init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_Init_Struct.Mode= GPIO_MODE_OUTPUT_PP;
    GPIO_Init_Struct.Pin= Relay_PIN;
    GPIO_Init_Struct.Pull= GPIO_NOPULL;
    GPIO_Init_Struct.Speed= GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(Relay_PORT, &GPIO_Init_Struct);
    
    HAL_GPIO_WritePin(Relay_PORT, Relay_PIN, GPIO_PIN_RESET);
}
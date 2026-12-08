#include    "DMA.h"


DMA_HandleTypeDef   hdma1;


void DMA_Init()
{
    __HAL_RCC_DMA2_CLK_ENABLE();
    
    hdma1.Instance = DMA2_Stream2;
    hdma1.Init.Channel = DMA_CHANNEL_4;
    hdma1.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma1.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma1.Init.MemInc = DMA_MINC_ENABLE;
    hdma1.Init.Mode = DMA_NORMAL;
    hdma1.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma1.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma1.Init.Priority = DMA_PRIORITY_HIGH;
    
    HAL_DMA_Init(&hdma1);
    
    HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);
    HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 2, 0);
}


void DMA1_Channel5_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma1);
}
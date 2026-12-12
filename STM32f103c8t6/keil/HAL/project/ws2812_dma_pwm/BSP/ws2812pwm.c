#include        "ws2812pwm.h"

static TIM_OC_InitTypeDef TIM2_PWM_Init_Struct= {0};
static GPIO_InitTypeDef   GPIO_Init_Struct;
static DMA_HandleTypeDef hdma_memtoph_channel5;
static TIM_HandleTypeDef htim2;

uint16_t pixel_color_mem[240]={0};
uint16_t pixel_bit_1=30;
uint16_t pixel_bit_0=17;
volatile uint8_t ws2812_dma_busy = 0;




void ws2812_PWM_Init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();
    
    
    hdma_memtoph_channel5.Instance= DMA1_Channel5;
    hdma_memtoph_channel5.Init.Direction= DMA_MEMORY_TO_PERIPH;
    hdma_memtoph_channel5.Init.MemInc= DMA_MINC_ENABLE;
    hdma_memtoph_channel5.Init.PeriphInc= DMA_PINC_DISABLE;
    hdma_memtoph_channel5.Init.MemDataAlignment= DMA_MDATAALIGN_HALFWORD;
    hdma_memtoph_channel5.Init.PeriphDataAlignment= DMA_PDATAALIGN_HALFWORD;
    hdma_memtoph_channel5.Init.Mode= DMA_NORMAL;
    hdma_memtoph_channel5.Init.Priority= DMA_PRIORITY_VERY_HIGH;

    
    HAL_DMA_Init(&hdma_memtoph_channel5);
    
    
    htim2.Instance= TIM2;
    htim2.Init.Prescaler= 0;
    htim2.Init.Period= 89;
    htim2.Init.ClockDivision= TIM_CLOCKDIVISION_DIV1;
    htim2.Init.CounterMode= TIM_COUNTERMODE_UP;
    htim2.Init.AutoReloadPreload= TIM_AUTORELOAD_PRELOAD_ENABLE;
    HAL_TIM_Base_Init(&htim2);
    
    
    TIM2_PWM_Init_Struct.OCMode=TIM_OCMODE_PWM1;
    TIM2_PWM_Init_Struct.Pulse= 0;
    TIM2_PWM_Init_Struct.OCPolarity= TIM_OCPOLARITY_HIGH;
    TIM2_PWM_Init_Struct.OCFastMode= TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&htim2, &TIM2_PWM_Init_Struct, TIM_CHANNEL_1);
    
    __HAL_TIM_ENABLE_OCxPRELOAD(&htim2, TIM_CHANNEL_1);
    
    GPIO_Init_Struct.Mode= GPIO_MODE_AF_PP;
    GPIO_Init_Struct.Pin= GPIO_PIN_0;
    GPIO_Init_Struct.Pull= GPIO_NOPULL;
    GPIO_Init_Struct.Speed= GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(GPIOA, &GPIO_Init_Struct);
    //HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    __HAL_LINKDMA(&htim2, hdma[TIM_DMA_ID_CC1], hdma_memtoph_channel5);
    
    HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);
    
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance==TIM2)
    {
        HAL_TIM_PWM_Stop_DMA(htim, TIM_CHANNEL_1);
        
        ws2812_dma_busy=0;
    }
}


void DMA1_Channel5_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_memtoph_channel5);
}


void pixel_set_color(uint8_t num, uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t color=(g<<16)|(r<<8)|b;
    uint16_t pixel_color_mem_begin=(24*num);
    for(int8_t i=0;i<24; i++)
    {
        if(color&0x00800000)
        {
            pixel_color_mem[pixel_color_mem_begin+i]=pixel_bit_1;
        }
        else
        {
            pixel_color_mem[pixel_color_mem_begin+i]=pixel_bit_0;
        }
        color= color<<1;
    }
}


void pixel_show()
{
    if(ws2812_dma_busy == 1)return;
    
    ws2812_dma_busy=1;
    HAL_TIM_PWM_Start_DMA(&htim2, TIM_CHANNEL_1, (uint32_t *)pixel_color_mem, 240);
}
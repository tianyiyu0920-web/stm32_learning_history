#include    "uart.h"


UART_HandleTypeDef  husart1;
GPIO_InitTypeDef    GPIO_Init_Struct;
USART_RXCBTypeDef   usart1_rxcb;


void UART_Init(uint32_t baudrate)
{
    usart1_rxcb.size = 0;
    usart1_rxcb.pusart_rx_buff = usart1_rxcb.usart_rx_buff;
    usart1_rxcb.RxClp_flag = 0;
    
    
    husart1.Instance = USART1;
    husart1.Init.BaudRate = baudrate;
    husart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    husart1.Init.Mode = UART_MODE_TX_RX;
    husart1.Init.OverSampling = UART_OVERSAMPLING_16;
    husart1.Init.Parity = UART_PARITY_NONE;
    husart1.Init.StopBits = UART_STOPBITS_2;
    husart1.Init.WordLength = UART_WORDLENGTH_8B;
    
    
    HAL_UART_Init(&husart1);
    
    HAL_UARTEx_ReceiveToIdle_DMA(&husart1, usart1_rxcb.usart_rx_buff, USART_RX_BUFFER_SIZE);
    
    DMA1_Channel5->CCR &= 0xFFFFFFFB;    /* Disable Half transfer interrupt */
}


void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_AFIO_CLK_ENABLE();
        __HAL_RCC_USART1_CLK_ENABLE();
        
        
        GPIO_Init_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_Init_Struct.Mode = GPIO_MODE_AF_PP;
        GPIO_Init_Struct.Pull = GPIO_NOPULL;
        GPIO_Init_Struct.Pin = USART_TX_PIN;
        HAL_GPIO_Init(USART_TX_PORT, &GPIO_Init_Struct);
        
        GPIO_Init_Struct.Mode = GPIO_MODE_INPUT;
        GPIO_Init_Struct.Pull = GPIO_PULLUP;
        GPIO_Init_Struct.Pin = USART_RX_PIN;
        HAL_GPIO_Init(USART_RX_PORT, &GPIO_Init_Struct);
        
        
        HAL_NVIC_EnableIRQ(USART1_IRQn);
        HAL_NVIC_SetPriority(USART1_IRQn, 2, 0);
        
        __HAL_LINKDMA(&husart1, hdmarx, hdma1);
    }
}


//void USART1_IRQHandler(void)
//{
//    if(USART1->SR&(1<<5))
//    {
//        usart1_rxcb.trxnow = HAL_GetTick();
//        if((usart1_rxcb.trxnow - usart1_rxcb.trxbefore)>50)
//        {
//            usart1_rxcb.pusart_rx_buff = usart1_rxcb.usart_rx_buff;
//            usart1_rxcb.count = 0;
//        }
//        if (usart1_rxcb.count < USART_RX_BUFFER_SIZE)
//        {
//            // 修正：向动态指针指向的地址写数据
//            *usart1_rxcb.pusart_rx_buff = (uint8_t)(USART1->DR); 
//            usart1_rxcb.pusart_rx_buff++;
//            usart1_rxcb.count++;
//        }
//        else
//        {
//            // 溢出时也要把DR读出来，否则会死机
//            volatile uint8_t dummy = USART1->DR; 
//        }
//        usart1_rxcb.trxbefore = usart1_rxcb.trxnow;
//    }
//}


void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&husart1);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *husart, uint16_t Size)
{
    if(husart->Instance == USART1)
    {
            usart1_rxcb.RxClp_flag = 1;
            usart1_rxcb.size = Size;
            HAL_UARTEx_ReceiveToIdle_DMA(&husart1, usart1_rxcb.usart_rx_buff, USART_RX_BUFFER_SIZE);
            
            DMA1_Channel5->CCR &= 0xFFFFFFFB;    /* Disable Half transfer interrupt */
    }
}
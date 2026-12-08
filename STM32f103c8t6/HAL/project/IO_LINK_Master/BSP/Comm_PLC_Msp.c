#include        "Comm_PLC_Msp.h"
#include        "FreeRTOS.h"
#include        "semphr.h"
#include        "IO_Link_Msp.h"


extern SemaphoreHandle_t Hardware_Update_Semaphore;
extern SemaphoreHandle_t IO_Link_Output_Semaphore;
extern SemaphoreHandle_t IO_Link_Input_Transmit_Semaphore;
extern UART_HandleTypeDef               huart_port1;
extern UART_HandleTypeDef               huart_port2;


void IO_Link_Expect(uint8_t *buff, uint16_t datalength);


SPI_HandleTypeDef       hspi2;
DMA_HandleTypeDef       hdma1_channel4;
DMA_HandleTypeDef       hdma1_channel5;
UART_HandleTypeDef      huart;
GPIO_InitTypeDef        GPIO_Comm_PLC_Struct;
uint32_t                IO_Link_Comm_Status = IO_Link_Apply_Frame;


__attribute__((aligned(4)))uint8_t                  Rx_Buff_PLC[512];
__attribute__((aligned(4)))uint8_t                  Tx_Buff_PLC[512];


void DMA_Init()
{
    __HAL_RCC_DMA1_CLK_ENABLE();
    
    
    hdma1_channel4.Instance = DMA1_Channel4;
    hdma1_channel4.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma1_channel4.Init.MemDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma1_channel4.Init.MemInc = DMA_MINC_ENABLE;
    hdma1_channel4.Init.Mode = DMA_NORMAL;
    hdma1_channel4.Init.PeriphDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma1_channel4.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma1_channel4.Init.Priority = DMA_PRIORITY_HIGH;
    
    
    HAL_DMA_Init(&hdma1_channel4);
    
    
    hdma1_channel5.Instance = DMA1_Channel5;
    hdma1_channel5.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma1_channel5.Init.MemDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma1_channel5.Init.MemInc = DMA_MINC_ENABLE;
    hdma1_channel5.Init.Mode = DMA_NORMAL;
    hdma1_channel5.Init.PeriphDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma1_channel5.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma1_channel5.Init.Priority = DMA_PRIORITY_HIGH;
    
    
    HAL_DMA_Init(&hdma1_channel5);
    
    /*DMA1_Channel4 SPI_Recieve     DMA1_Channel5 SPI_Transmit*/
    HAL_NVIC_EnableIRQ(DMA1_Channel4_IRQn);
    HAL_NVIC_SetPriority(DMA1_Channel4_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel5_IRQn);
    HAL_NVIC_SetPriority(DMA1_Channel5_IRQn, 2, 0);
}


void SPI_Init()
{
    hspi2.Instance = SPI2;
    hspi2.Init.Mode = SPI_MODE_SLAVE;
    hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_2;
    hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi2.Init.Direction = SPI_DIRECTION_2LINES;
    hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi2.Init.NSS = SPI_NSS_HARD_INPUT;
    hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
    
    HAL_SPI_Init(&hspi2);
    
    __HAL_LINKDMA(&hspi2, hdmarx, hdma1_channel4);
    __HAL_LINKDMA(&hspi2, hdmatx, hdma1_channel5);
}


void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
    __HAL_RCC_SPI2_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_AFIO_CLK_ENABLE();
    
    
    GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_AF_PP;
    GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_14;
    GPIO_Comm_PLC_Struct.Pull = GPIO_NOPULL;
    GPIO_Comm_PLC_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_Comm_PLC_Struct);
    
    
    GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_AF_INPUT;
    GPIO_Comm_PLC_Struct.Pull = GPIO_PULLDOWN;
    GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_13;
    HAL_GPIO_Init(GPIOB, &GPIO_Comm_PLC_Struct);
    
    
    GPIO_Comm_PLC_Struct.Pull = GPIO_PULLUP;
    GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_12 | GPIO_PIN_15;
    HAL_GPIO_Init(GPIOB, &GPIO_Comm_PLC_Struct);
}


void UART_Init(const IO_Link_Port_HW_TypeDef *io_link_hw, uint32_t baudrate)
{
    io_link_hw->UART->Instance = io_link_hw->UART_Instance;
    io_link_hw->UART->Init.BaudRate = baudrate;
    io_link_hw->UART->Init.HwFlowCtl = UART_HWCONTROL_NONE;
    io_link_hw->UART->Init.Mode = UART_MODE_TX_RX;
    io_link_hw->UART->Init.OverSampling = UART_OVERSAMPLING_16;
    io_link_hw->UART->Init.Parity = UART_PARITY_NONE;
    io_link_hw->UART->Init.StopBits = UART_STOPBITS_2;
    io_link_hw->UART->Init.WordLength = UART_WORDLENGTH_8B;
    HAL_UART_Init(io_link_hw->UART);
    
    io_link_hw->DMA->Instance = io_link_hw->DMA_Instance;
    io_link_hw->DMA->Init.Direction = DMA_PERIPH_TO_MEMORY;
    io_link_hw->DMA->Init.MemDataAlignment = DMA_PDATAALIGN_BYTE;
    io_link_hw->DMA->Init.MemInc = DMA_MINC_ENABLE;
    io_link_hw->DMA->Init.Mode = DMA_NORMAL;
    io_link_hw->DMA->Init.PeriphDataAlignment = DMA_MDATAALIGN_BYTE;
    io_link_hw->DMA->Init.PeriphInc = DMA_PINC_DISABLE;
    io_link_hw->DMA->Init.Priority = DMA_PRIORITY_MEDIUM;
    HAL_DMA_Init(io_link_hw->DMA);
    
    __HAL_LINKDMA(io_link_hw->UART, hdmarx, *(io_link_hw->DMA));
}


void HAL_UART_MspInit(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        __HAL_RCC_USART2_CLK_ENABLE();
        __HAL_RCC_DMA1_CLK_ENABLE();
        __HAL_RCC_AFIO_CLK_ENABLE();
        GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_INPUT;
        GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_3;
        GPIO_Comm_PLC_Struct.Pull = GPIO_PULLUP;
        GPIO_Comm_PLC_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOA, &GPIO_Comm_PLC_Struct);
        
        GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_AF_PP;
        GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_2;
        GPIO_Comm_PLC_Struct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOA, &GPIO_Comm_PLC_Struct);
        
        GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_IT_RISING;
        GPIO_Comm_PLC_Struct.Pull = GPIO_PULLDOWN;
        GPIO_Comm_PLC_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
        GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_1;
        HAL_GPIO_Init(GPIOA, &GPIO_Comm_PLC_Struct);
        
        HAL_NVIC_EnableIRQ(USART2_IRQn);
        HAL_NVIC_SetPriority(USART2_IRQn, 2, 0);
    }
    else if(huart->Instance == USART3)
    {
        __HAL_RCC_USART3_CLK_ENABLE();
        __HAL_RCC_DMA1_CLK_ENABLE();
        __HAL_RCC_AFIO_CLK_ENABLE();
        GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_INPUT;
        GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_11;
        GPIO_Comm_PLC_Struct.Pull = GPIO_PULLUP;
        GPIO_Comm_PLC_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(GPIOB, &GPIO_Comm_PLC_Struct);
        
        GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_AF_PP;
        GPIO_Comm_PLC_Struct.Pin = GPIO_PIN_10;
        GPIO_Comm_PLC_Struct.Pull = GPIO_NOPULL;
        HAL_GPIO_Init(GPIOB, &GPIO_Comm_PLC_Struct);
        
        HAL_NVIC_EnableIRQ(USART3_IRQn);
        HAL_NVIC_SetPriority(USART3_IRQn, 2, 0);
    }
}


void USART2_IRQHandler()
{
    HAL_UART_IRQHandler(&huart_port1);
}


void USART3_IRQHandler()
{
    HAL_UART_IRQHandler(&huart_port2);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t size)
{
    if(huart->Instance == USART2)
    {
        IO_Link_Port_Pool[0].io_slave_return_flag = 1;
    }
    else if(huart->Instance == USART3)
    {
        IO_Link_Port_Pool[1].io_slave_return_flag = 1;
    }
}


void IO_Link_Send2Slave(const IO_Link_Port_HW_TypeDef *io_link, uint8_t *buff, uint16_t datalength)
{
    HAL_UART_Transmit(io_link->UART, buff, datalength, 1000);
}


void IO_Link_Expect2Slave(const IO_Link_Port_HW_TypeDef *io_link, uint8_t *buff, uint16_t datalength)
{
    HAL_UARTEx_ReceiveToIdle_DMA(io_link->UART, buff, datalength);
}


void Baudrate_Change(const IO_Link_Port_HW_TypeDef *io_link_hw, uint32_t baudrate)
{
    uint32_t pclk;
    CLEAR_BIT(io_link_hw->UART_Instance->CR1, USART_CR1_UE);
    
    if(io_link_hw->UART_Instance == USART1)
    {
        pclk = HAL_RCC_GetPCLK2Freq();
    }
    else
    {
        pclk = HAL_RCC_GetPCLK1Freq();
    }
    
    io_link_hw->UART_Instance->BRR = (uint16_t)((pclk+(baudrate/2U))/baudrate);
    io_link_hw->UART->Init.BaudRate = baudrate;
    SET_BIT(io_link_hw->UART_Instance->CR1, USART_CR1_UE);
}


void IO_Link_Comm_Init()
{
    hioht.IO_Link_Status = IO_Link_OK;
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    
    GPIO_Comm_PLC_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Comm_PLC_Struct.Pin = BUSY_LINE_PIN;
    GPIO_Comm_PLC_Struct.Pull = GPIO_NOPULL;
    GPIO_Comm_PLC_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    
    HAL_GPIO_Init(BUSY_LINE_PORT, &GPIO_Comm_PLC_Struct);
    
    
    HAL_GPIO_WritePin(CONNECT_PORT, CONNECT_PIN, GPIO_PIN_SET);
    GPIO_Comm_PLC_Struct.Pin = CONNECT_PIN;
    HAL_GPIO_Init(CONNECT_PORT, &GPIO_Comm_PLC_Struct);
    
    
    IO_Link_Expect(Rx_Buff_PLC, 1);
    BUSY_LINE(1);
}


void IO_Link_Expect(uint8_t *buff, uint16_t datalength)
{
    HAL_SPI_Receive_DMA(&hspi2, buff, datalength);
}


void IO_Link_Transmit(uint8_t *Txbuff, uint8_t *Rxbuff, uint16_t datalength)
{
    HAL_SPI_TransmitReceive_DMA(&hspi2, Txbuff, Rxbuff, datalength);
}


void DMA1_Channel4_IRQHandler()
{
    HAL_DMA_IRQHandler(&hdma1_channel4);
}


void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if(hspi->Instance == SPI2)
    {
        BUSY_LINE(0);
        switch(IO_Link_Comm_Status)
        {
            case(IO_Link_Apply_Frame):
                switch(Rx_Buff_PLC[0])
                {
                    case(IO_Link_Hardware_Frame):
                        IO_Link_Comm_Status = IO_Link_Hardware_Frame;
                        IO_Link_Expect(Rx_Buff_PLC, IO_LINK_HARDWARETABLE_SIZE);
                        BUSY_LINE(1);
                        break;
                    case(IO_Link_Output_Frame):
                        IO_Link_Expect(Rx_Buff_PLC, OUTPUTFRAME_SIZE);
                        IO_Link_Comm_Status = IO_Link_Output_Frame;
                        BUSY_LINE(1);
                        break;
                    case(IO_Link_Input_Frame):
                        IO_Link_Transmit(Tx_Buff_PLC, Rx_Buff_PLC, INPUTFRAME_SIZE);
                        IO_Link_Comm_Status = IO_Link_Input_Frame;
                        xSemaphoreGiveFromISR(IO_Link_Input_Transmit_Semaphore, NULL);
                        break;
                    case(IO_Link_CheckStatus_Frame):
                        IO_Link_Transmit((uint8_t*)&(hioht.IO_Link_Status), Rx_Buff_PLC, CHECKSTATUS_SIZE);
                        IO_Link_Comm_Status = IO_Link_CheckStatus_Frame;
                        BUSY_LINE(1);
                        break;
                    default:
                        BUSY_LINE(1);
                        break;
                }
                break;
            case(IO_Link_Hardware_Frame):
                IO_Link_Comm_Status = IO_Link_Apply_Frame;
                IO_Link_Expect(Rx_Buff_PLC, APPLYFRAME_SIZE);
                
                xSemaphoreGiveFromISR(Hardware_Update_Semaphore,NULL);
                break;
            case(IO_Link_Output_Frame):
                IO_Link_Comm_Status = IO_Link_Apply_Frame;
                IO_Link_Expect(Rx_Buff_PLC, APPLYFRAME_SIZE);
                xSemaphoreGiveFromISR(IO_Link_Output_Semaphore,NULL);
                break;
        }
    }
}


void DMA1_Channel5_IRQHandler()
{
    HAL_DMA_IRQHandler(&hdma1_channel5);
}


void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    BUSY_LINE(0);
    if(hspi->Instance == SPI2)
    {
        switch(IO_Link_Comm_Status)
        {
            case(IO_Link_CheckStatus_Frame):
                IO_Link_Comm_Status = IO_Link_Apply_Frame;
                IO_Link_Expect(Rx_Buff_PLC, APPLYFRAME_SIZE);
                BUSY_LINE(1);
                break;
            case(IO_Link_Input_Frame):
                IO_Link_Comm_Status = IO_Link_Apply_Frame;
                IO_Link_Expect(Rx_Buff_PLC, APPLYFRAME_SIZE);
                BUSY_LINE(1);
                break;
        }
    }
}

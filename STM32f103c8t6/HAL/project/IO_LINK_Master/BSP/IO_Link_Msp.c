#include        "IO_Link_Msp.h"
#include        "Comm_PLC_Msp.h"


GPIO_InitTypeDef                                                        GPIO_IO_Link_Msp_Struct;
__attribute__((aligned(4)))IO_Link_Port_Process_TypeDef                 IO_Link_Port_Pool[MAX_PORT_COUNT] = {0};
IO_Link_HarewareTable_Handle                                            hioht;
IO_Link_Process_Frame_TypeDef                                           IO_Link_Process_Frame;
uint32_t                                                                IO_Link_HardwareTable_Buff[(IO_LINK_HARDWARETABLE_SIZE+3)/4];


UART_HandleTypeDef                  huart_port1;
UART_HandleTypeDef                  huart_port2;
DMA_HandleTypeDef                   hdma_port1;
DMA_HandleTypeDef                   hdma_port2;


const IO_Link_Port_HW_TypeDef IO_Link_Port_HW_Pool[MAX_PORT_COUNT] = 
{
    {&huart_port1, USART2, &hdma_port1, DMA1_Channel6, GPIOA, GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_2},
    {&huart_port2, USART3, &hdma_port2, DMA1_Channel3, GPIOB, GPIO_PIN_0, GPIO_PIN_10, GPIO_PIN_11, GPIO_PIN_10},
};


IO_Link_State_TypeDef IO_Link_Hardware_memset()
{
    uint32_t *pmemset_read = (uint32_t*)Rx_Buff_PLC;
    if(((IO_Link_Master_Header_Config_TypeDef*)pmemset_read)->port_totalcount != MAX_PORT_COUNT)
    {
        hioht.IO_Link_Status = IO_Link_WrongPortCount;
        return IO_Link_WrongPortCount;
    }
    for(uint32_t i=0;i<((IO_LINK_HARDWARETABLE_SIZE+3)/4);i++)
    {
        IO_Link_HardwareTable_Buff[i] = pmemset_read[i];
    }
    hioht.IO_Link_Status = IO_Link_OK;
    return IO_Link_OK;
}


IO_Link_State_TypeDef IO_Link_Hardware_Flash_Update()
{
    uint32_t Flash_Add = HARDWARETABLE_FLASH_ADD;
    uint32_t pageerror = 0;
    uint32_t Hardware_Table_Size = IO_LINK_HARDWARETABLE_SIZE;
    uint32_t Flash_Program_Size = Hardware_Table_Size/4;
    hioht.Flash_Add = (uint32_t*)HARDWARETABLE_FLASH_ADD;
    if(Hardware_Table_Size % 4)Flash_Program_Size ++;
    
    FLASH_EraseInitTypeDef  Erase_Init_Struct;
    
    Erase_Init_Struct.TypeErase = FLASH_TYPEERASE_PAGES;
    Erase_Init_Struct.NbPages = 1;
    Erase_Init_Struct.PageAddress = HARDWARETABLE_EXIST_ADD;
    
    HAL_FLASH_Unlock();
    __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPERR);
    
    if(HAL_FLASHEx_Erase(&Erase_Init_Struct, &pageerror) != HAL_OK)
    {
        HAL_FLASH_Lock();
        hioht.IO_Link_Status = IO_Link_Flash_Error;
        return IO_Link_Flash_Error;
    }
    if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, HARDWARETABLE_EXIST_ADD, 0) != HAL_OK)
    {
        HAL_FLASH_Lock();
        hioht.IO_Link_Status = IO_Link_Flash_Error;
        return IO_Link_Flash_Error;
    }
    for(uint32_t i=0;i<Flash_Program_Size;i++)
    {
        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, HARDWARETABLE_FLASH_ADD + (4*i), IO_Link_HardwareTable_Buff[i]) != HAL_OK)
        {
            HAL_FLASH_Lock();
            hioht.IO_Link_Status = IO_Link_Flash_Error;
            return IO_Link_Flash_Error;
        }
    }
    HAL_FLASH_Lock();
    hioht.IO_Link_Status = IO_Link_OK;
    return IO_Link_OK;
}


void IO_Link_Init()
{
    hioht.size = IO_LINK_HARDWARETABLE_SIZE;
    hioht.Flash_Add = (uint32_t*)HARDWARETABLE_FLASH_ADD;
    hioht.HW_Init_Flag = (uint32_t*)HARDWARETABLE_EXIST_ADD;
    DMA_Init();
    SPI_Init();
    IO_Link_Comm_Init();
    hioht.IO_Link_Status = IO_Link_OK;
}


void IO_Link_Set_SDIO_Input(IO_Link_Port_Process_TypeDef *IO_Link_Port, IO_Link_Port_HW_TypeDef *IO_Link_HW)
{
    GPIO_IO_Link_Msp_Struct.Mode = GPIO_MODE_INPUT;
    GPIO_IO_Link_Msp_Struct.Pin = IO_Link_HW->Digital_Pin;
    GPIO_IO_Link_Msp_Struct.Pull = GPIO_PULLDOWN;
    GPIO_IO_Link_Msp_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    
    HAL_GPIO_Init(IO_Link_HW->Port, &GPIO_IO_Link_Msp_Struct);
}


void IO_Link_Set_SDIO_Output(IO_Link_Port_Process_TypeDef *IO_Link_Port, IO_Link_Port_HW_TypeDef *IO_Link_HW)
{
    uint8_t port_index = IO_Link_Port->index;
    switch(port_index)
    {
        case(0x01):
            __HAL_RCC_GPIOA_CLK_ENABLE();
            break;
        case(0x02):
            __HAL_RCC_GPIOB_CLK_ENABLE();
            break;
    }
    GPIO_IO_Link_Msp_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_IO_Link_Msp_Struct.Pin = IO_Link_HW->Digital_Pin;
    GPIO_IO_Link_Msp_Struct.Pull = GPIO_NOPULL;
    GPIO_IO_Link_Msp_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    
    
    HAL_GPIO_Init(IO_Link_HW->Port, &GPIO_IO_Link_Msp_Struct);
}


IO_Link_State_TypeDef IO_Link_Wait_Slave_Return(IO_Link_Port_Process_TypeDef *io_link, uint32_t timeout)
{
    uint32_t Tick = HAL_GetTick();
    while(!(io_link->io_slave_return_flag))
    {
        if((HAL_GetTick()-Tick)>timeout)return IO_Link_Slave_Timeout;
    }
    return IO_Link_OK;
}


/*COM1 (4.8k)¡¢COM2 (38.4k)¡¢COM3 (230.4k)*/
const uint32_t Baudrate[3] = {COM3,COM2,COM1,};
IO_Link_State_TypeDef IO_Link_Set_IO_Mode(IO_Link_Port_Process_TypeDef *io_link, const IO_Link_Port_HW_TypeDef *io_link_hw)
{
    io_link->io_slave_init_cp_flag = 0;
    UART_Init(io_link_hw, COM3);
    for(uint8_t i=0;i<3;i++)
    {
        Baudrate_Change(io_link_hw, Baudrate[i]);
        pack_u32_msb(io_link->Txbuff, IO_SLAVE_WAKE_UP);
        io_link->io_slave_return_flag = 0;
        IO_Link_Expect2Slave(io_link_hw, io_link->Rxbuff, 32);
        IO_Link_Send2Slave(io_link_hw, io_link->Txbuff, 4);
        if(IO_Link_Wait_Slave_Return(io_link, 50) != IO_Link_OK)
        {
            HAL_UART_AbortReceive(io_link_hw->UART);
            continue;
        }
        (io_link->io_slave_return_flag) = 0;
        if(unpack_u32_msb(io_link->Rxbuff) != SLAVE_WAKEUP_FRAME)
        {
            continue;
        }
        pack_u32_msb(io_link->Txbuff, IO_REQUEST_VENDER_ID);
        IO_Link_Expect2Slave(io_link_hw, io_link->Rxbuff, 32);
        IO_Link_Send2Slave(io_link_hw, io_link->Txbuff, 4);
        if(IO_Link_Wait_Slave_Return(io_link, 50) != IO_Link_OK)
        {
            HAL_UART_AbortReceive(io_link_hw->UART);
            continue;
        }
        (io_link->io_slave_return_flag) = 0;
        if(unpack_u16_msb(io_link->Rxbuff) != io_link->vender_id)continue;
        pack_u32_msb(io_link->Txbuff, IO_REQUEST_DEVICE_ID);
        IO_Link_Expect2Slave(io_link_hw, io_link->Rxbuff, 32);
        IO_Link_Send2Slave(io_link_hw, io_link->Txbuff, 4);
        if(IO_Link_Wait_Slave_Return(io_link, 50) != IO_Link_OK)
        {
            HAL_UART_AbortReceive(io_link_hw->UART);
            continue;
        }
        (io_link->io_slave_return_flag) = 0;
        if(unpack_u32_msb(io_link->Rxbuff) != io_link->device_id)continue;
        io_link->io_slave_init_cp_flag = 1;
        break;
    }
    if(io_link->io_slave_init_cp_flag == 1)
    {
        return IO_Link_OK;
    }
    else
    {
        return IO_Link_Error;
    }
}


void IO_Link_Fault()
{
    while(1);
}


void IO_Link_Input_Capture(IO_Link_Port_Process_TypeDef* io_link, const IO_Link_Port_HW_TypeDef *io_link_hw)
{
    uint8_t index = io_link->index;
    uint8_t mode = io_link->mode;
    uint8_t current_value = 0;
    static uint8_t count[MAX_PORT_COUNT];
    switch(mode)
    {
        case(PORT_SDIO_INPUT):
            current_value = HAL_GPIO_ReadPin(io_link_hw->Port, io_link_hw->Digital_Pin);
            if(current_value != IO_Link_Process_Frame.pd_in[io_link->index][0])
            {
                count[io_link->index]++;
                if(count[io_link->index] > 3)
                {
                    IO_Link_Process_Frame.pd_in[io_link->index][0] = current_value;
                    count[io_link->index] = 0;
                }
            }
            else
            {
                count[io_link->index] = 0;
            }
            break;
        case(PORT_IO_LINK):
            pack_u32_msb(io_link->Txbuff, IO_REQUEST_DATA_FROM_SLAVE);
            IO_Link_Expect2Slave(io_link_hw, io_link->Rxbuff, 32);
            IO_Link_Send2Slave(io_link_hw, io_link->Txbuff, 4);
            if(IO_Link_Wait_Slave_Return(io_link, 50) != IO_Link_OK)hioht.IO_Link_Status = IO_Link_Slave_Error;
            for(uint8_t i=0;i<io_link->io_data_length;i++)
            {
                IO_Link_Process_Frame.pd_in[io_link->index][i] = io_link->Rxbuff[(io_link->io_data_length)-i-1];
            }
            hioht.IO_Link_Status = IO_Link_OK;
    }
}
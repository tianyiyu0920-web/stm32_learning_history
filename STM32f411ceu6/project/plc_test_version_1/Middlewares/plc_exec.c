#include    "plc_exec.h"


//uint8_t             *Code_Exist_Flag_1 = (uint8_t*)PROGRAMM_EXIST_FLAG_1;
//uint8_t             *Code_Exist_Flag_2 = (uint8_t*)PROGRAMM_EXIST_FLAG_2;


GPIO_InitTypeDef    GPIO_Init_plc_Struct;


void plc_Init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    GPIO_Init_plc_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init_plc_Struct.Pull = GPIO_NOPULL;
    GPIO_Init_plc_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_Init_plc_Struct.Alternate = 0;
    GPIO_Init_plc_Struct.Pin = plc_output_pin_0|plc_output_pin_1|plc_output_pin_2|plc_output_pin_3|
                               plc_output_pin_4|plc_output_pin_5|plc_output_pin_6|plc_output_pin_7;
    HAL_GPIO_Init(plc_output_port, &GPIO_Init_plc_Struct);
    
    GPIO_Init_plc_Struct.Pull = GPIO_PULLDOWN;
    GPIO_Init_plc_Struct.Pin = plc_input_pin_0|plc_input_pin_1|plc_input_pin_2|plc_input_pin_3|
                               plc_input_pin_4|plc_input_pin_5|plc_input_pin_6|plc_input_pin_7;
    HAL_GPIO_Init(plc_input_port, &GPIO_Init_plc_Struct);
}


HAL_StatusTypeDef programm_update(uint32_t Program_Flash_ADD)
{
    if(usart1_rxcb.RxClp_flag)
    {
        uint32_t Flash_Add = (Program_Flash_ADD + 8);
        uint32_t PageError;
        uint32_t Code_Transfer_Size = (usart1_rxcb.size-8);
        
        FLASH_EraseInitTypeDef  Erase_Init_Struct;
        
        Erase_Init_Struct.TypeErase = FLASH_TYPEERASE_SECTORS;
        Erase_Init_Struct.NbSectors = 1;
        Erase_Init_Struct.Sector = FLASH_SECTOR_7;
        Erase_Init_Struct.VoltageRange = FLASH_VOLTAGE_RANGE_3;
        
        HAL_FLASH_Unlock();
        __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_WRPERR | 
                               FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR | FLASH_FLAG_PGSERR);
        
        if(HAL_FLASHEx_Erase(&Erase_Init_Struct,&PageError) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
        
        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, Program_Flash_ADD, 0) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
        if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, Program_Flash_ADD+4, Code_Transfer_Size) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
        for(uint32_t i=0;i<(Code_Transfer_Size);i++)
        {
            uint32_t index = 4*i;
            uint32_t temp = (usart1_rxcb.usart_rx_buff[index]|(usart1_rxcb.usart_rx_buff[index+1]<<8)|
                            (usart1_rxcb.usart_rx_buff[index+2]<<16)|(usart1_rxcb.usart_rx_buff[index+3]<<24));
            if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, Flash_Add, temp) == HAL_OK)
            {
                Flash_Add +=4;
            }
            else
            {
                HAL_FLASH_Lock();
                return HAL_ERROR;
            }
        }
        HAL_FLASH_Lock();
        usart1_rxcb.RxClp_flag = 0;
        return HAL_OK;
        
    }
    return HAL_OK;
}


void plc_task(PLC_VM_Context *vm)
{
    uint8_t *Program_Flash_ADD = (uint8_t*)vm->Flash_ADD;
    input_capture();
    plc_execute(vm, Program_Flash_ADD);
    output_generate();
}
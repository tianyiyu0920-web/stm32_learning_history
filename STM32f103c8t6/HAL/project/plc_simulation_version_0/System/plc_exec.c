#include    "plc_exec.h"


uint8_t input[2] = {0};
uint8_t output[2] = {0};
uint8_t *Code_Exist_Flag = (uint8_t*)PROGRAMM_EXIST_FLAG;
GPIO_InitTypeDef    GPIO_Init_plc_Struct;


void plc_Init()
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    GPIO_Init_plc_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init_plc_Struct.Pull = GPIO_NOPULL;
    GPIO_Init_plc_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_Init_plc_Struct.Pin = plc_output_pin_0;
    HAL_GPIO_Init(plc_output_port, &GPIO_Init_plc_Struct);
    
    GPIO_Init_plc_Struct.Pull = GPIO_PULLDOWN;
    GPIO_Init_plc_Struct.Pin = plc_input_pin_0;
    HAL_GPIO_Init(plc_input_port, &GPIO_Init_plc_Struct);
    
    GPIO_Init_plc_Struct.Pin = plc_input_pin_1;
    HAL_GPIO_Init(plc_input_port, &GPIO_Init_plc_Struct);
}


void input_capture()
{
    static uint8_t count[2] = {0,0};
    static uint8_t trigger_flag[2] = {0,0};
    for(uint8_t i=0;i<2;i++)
    {
        uint8_t current_level = plc_read_input(i);
        if(current_level != input[i])
        {
            count[i] ++;
            if(count[i]>=3)
            {
                input[i] = current_level;
                count[i] = 0;
            }
        }
        else
        {
            count[i] = 0;
        }
    }
}


HAL_StatusTypeDef programm_update()
{
    if(usart1_rxcb.RxClp_flag)
    {
        uint32_t Flash_Add = EXECCODE_AREA;
        uint32_t PageError;
        uint32_t Code_Transfer_Size = (usart1_rxcb.size/4);
        uint8_t erase_page_Nb = (usart1_rxcb.size/1024);
        if(usart1_rxcb.size%1024)erase_page_Nb++;
        
        FLASH_EraseInitTypeDef  Erase_Init_Struct;
        
        Erase_Init_Struct.TypeErase = FLASH_TYPEERASE_PAGES;
        Erase_Init_Struct.NbPages = erase_page_Nb;
        Erase_Init_Struct.PageAddress = EXECCODE_AREA;
        
        HAL_FLASH_Unlock();
        __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPERR);
        
        if(HAL_FLASHEx_Erase(&Erase_Init_Struct,&PageError) != HAL_OK)
        {
            HAL_FLASH_Lock();
            return HAL_ERROR;
        }
        for(uint32_t i=0;i<Code_Transfer_Size;i++)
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
        
        if(*Code_Exist_Flag)
        {
            HAL_FLASH_Unlock();
            __HAL_FLASH_CLEAR_FLAG(FLASH_FLAG_EOP|FLASH_FLAG_PGERR|FLASH_FLAG_WRPERR);
            Erase_Init_Struct.PageAddress = PROGRAMM_EXIST_FLAG;
            Erase_Init_Struct.NbPages = 1;
            if(HAL_FLASHEx_Erase(&Erase_Init_Struct,&PageError) != HAL_OK)
            {
                HAL_FLASH_Lock();
                return HAL_ERROR;
            }
            if(HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, PROGRAMM_EXIST_FLAG, 0x00000000) != HAL_OK)
            {
                HAL_FLASH_Lock();
                return HAL_ERROR;
            }
            HAL_FLASH_Lock();
            return HAL_OK;
        }
        return HAL_OK;
        
    }
    return HAL_OK;
}


void plc_execute()
{
    uint8_t *pcode = (uint8_t *)EXECCODE_AREA;
    uint32_t round = 0;
    uint8_t operation = 0;
    uint8_t region = 0;
    uint8_t add = 0;
    uint8_t parameter = 0;
    uint8_t *value = NULL;
    uint8_t result = 0;
    while(1)
    {
        operation = pcode[round];
        region = pcode[round+1];
        add = pcode[round+2];
        parameter = pcode[round+3];
        round += 4;
        if(region == 0x01)value = (input+add);
        else if(region == 0x02)value = (output+add);
        
        switch(operation)
        {
            case(LD):
                result = (*value);
                break;
            case(OR):
                result = result|(*value);
                break;
            case(AND):
                result = result&(*value);
                break;
            case(NOT):
                result = !result;
                break;
            case(ANN):
                result = result&(!(*value));
                break;
            case(ORN):
                result = result|(!(*value));
                break;
            case(OUT):
                (*value) = result;
                break;
            case(0xFF):
                return;
        }
    }
}


void output_generate()
{
    uint32_t BSRR_buff = 0;
    for(uint8_t i=0;i<2;i++)
    {
        BSRR_buff |= ((1U<<i)<<(16*(!output[i])));
    }
    plc_output_port->BSRR = BSRR_buff;
}
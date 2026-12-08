#include     "SDMMC.h"


SD_HandleTypeDef            hsd1;
HAL_SD_CardInfoTypeDef      hsdinfo;
GPIO_InitTypeDef            GPIO_Init_Struct_SDMMC;

HAL_StatusTypeDef SD_Init()
{
    hsd1.Instance = SDMMC1;
    hsd1.Init.BusWide = SDMMC_BUS_WIDE_4B;
    hsd1.Init.ClockDiv = 3;
    hsd1.Init.ClockEdge = SDMMC_CLOCK_EDGE_RISING;
    hsd1.Init.ClockPowerSave = SDMMC_CLOCK_POWER_SAVE_DISABLE;
    hsd1.Init.HardwareFlowControl = SDMMC_HARDWARE_FLOW_CONTROL_DISABLE;
    
    return HAL_SD_Init(&hsd1);
}


void HAL_SD_MspInit(SD_HandleTypeDef *hsd)
{
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_SDMMC1_CLK_ENABLE();
    
    GPIO_Init_Struct_SDMMC.Alternate = GPIO_AF12_SDMMC1;
    GPIO_Init_Struct_SDMMC.Mode = GPIO_MODE_AF_PP;
    GPIO_Init_Struct_SDMMC.Pull = GPIO_NOPULL;
    GPIO_Init_Struct_SDMMC.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_D0_PIN;
    HAL_GPIO_Init(SDMMC_D0_PORT, &GPIO_Init_Struct_SDMMC);
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_CK_PIN;
    HAL_GPIO_Init(SDMMC_CK_PORT, &GPIO_Init_Struct_SDMMC);
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_D1_PIN;
    HAL_GPIO_Init(SDMMC_D1_PORT, &GPIO_Init_Struct_SDMMC);
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_D2_PIN;
    HAL_GPIO_Init(SDMMC_D2_PORT, &GPIO_Init_Struct_SDMMC);
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_D3_PIN;
    HAL_GPIO_Init(SDMMC_D3_PORT, &GPIO_Init_Struct_SDMMC);
    
    GPIO_Init_Struct_SDMMC.Pin = SDMMC_CMD_PIN;
    HAL_GPIO_Init(SDMMC_CMD_PORT, &GPIO_Init_Struct_SDMMC);
}


uint8_t get_sd_transfer_state()
{
    return ((HAL_SD_GetCardState(&hsd1) == HAL_SD_CARD_TRANSFER) ? SD_TRANSFER_OK:SD_TRANSFER_BUSY);
}


uint8_t SD_Read_Block(uint8_t *buf, uint32_t sector, uint32_t cnt)
{
    uint8_t sta = HAL_OK;
    uint32_t timeout = SD_TIMEOUT;
    uint32_t lssector = sector;
    __disable_irq();
    sta = HAL_SD_ReadBlocks(&hsd1, (uint8_t *)buf, lssector, cnt, SD_TIMEOUT);
    
    while(get_sd_transfer_state() != SD_TRANSFER_OK)
    {
        if((timeout--) == 0)
        {
            sta = SD_TRANSFER_BUSY;
            break;
        }
    }
    
    __enable_irq();
    return sta;
}


uint8_t SD_Write_Block(uint8_t *buf, uint32_t sector, uint32_t cnt)
{
    uint8_t sta = HAL_OK;
    uint32_t timeout = SD_TIMEOUT;
    uint32_t lssector = sector;
    __disable_irq();
    sta = HAL_SD_WriteBlocks(&hsd1, (uint8_t*)buf, lssector, cnt, SD_TIMEOUT);
    while(get_sd_transfer_state() != SD_TRANSFER_OK)
    {
        if((timeout--) == 0)
        {
            sta = SD_TRANSFER_BUSY;
            break;
        }
    }
    
    __enable_irq();
    return sta;
}
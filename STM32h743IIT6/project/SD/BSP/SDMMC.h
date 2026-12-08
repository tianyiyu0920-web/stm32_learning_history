#ifndef     _SDMMC_H
#define     _SDMMC_H
#include    "main.h"


#define     SDMMC_D0_PORT       GPIOC
#define     SDMMC_D1_PORT       GPIOC
#define     SDMMC_D2_PORT       GPIOC
#define     SDMMC_D3_PORT       GPIOC
#define     SDMMC_CMD_PORT      GPIOD
#define     SDMMC_CK_PORT       GPIOC


#define     SDMMC_D0_PIN        GPIO_PIN_8
#define     SDMMC_D1_PIN        GPIO_PIN_9
#define     SDMMC_D2_PIN        GPIO_PIN_10
#define     SDMMC_D3_PIN        GPIO_PIN_11
#define     SDMMC_CMD_PIN       GPIO_PIN_2
#define     SDMMC_CK_PIN        GPIO_PIN_12


#define SD_TIMEOUT          ((uint32_t)100000000)
#define SD_TRANSFER_OK      ((uint8_t)0x00)
#define SD_TRANSFER_BUSY    ((uint8_t)0x01)


HAL_StatusTypeDef SD_Init();
uint8_t get_sd_transfer_state();
uint8_t SD_Read_Block(uint8_t *buf, uint32_t sector, uint32_t cnt);
uint8_t SD_Write_Block(uint8_t *buf, uint32_t sector, uint32_t cnt);


extern SD_HandleTypeDef          hsd1;


#endif

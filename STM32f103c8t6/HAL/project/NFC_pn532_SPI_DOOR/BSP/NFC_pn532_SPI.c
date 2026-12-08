#include  "NFC_pn532_SPI.h"


uint8_t PN532_Cmd_RD= 0x03;
uint8_t PN532_Cmd_WR= 0x01;
uint8_t PN532_Cmd_GetState= 0x02;

uint32_t Passwort[9]=
{
    0xC0D726A9,
    0xA0A948E7,
    0x47B52507,
    0xC2E00907,
    0xA01A62E7,
    0xD12886AD,
    0x39951D07,
    0x84300A07,
    0xB160730C,
};


void SPI_Delay()
{
    volatile uint8_t i=5;
    while(i--);
}


extern SPI_HandleTypeDef hspi1;


GPIO_InitTypeDef GPIO_InitStruct;


HAL_StatusTypeDef PN532_RD_IRQ()
{
    uint32_t tickstart;
    tickstart = HAL_GetTick();
    
    while(PN532_Rd_IRQ() == GPIO_PIN_SET)
    {
        if(((HAL_GetTick())-(tickstart))>1000)
        {
            return HAL_TIMEOUT;
        }
    }
    return HAL_OK;
}


HAL_StatusTypeDef PN532_SAMC(void)
{
    const uint8_t PN532_SAM[12] = {0x00, 0x00, 0xFF, 0x05, 0xFB, 0xD4, 0x14, 0x01, 0x14, 0x01, 0x02, 0x00};
    uint8_t PN532_SAMC_RX_BUF[9] = {0};
    uint8_t PN532_ACK_BUF[6]= {0};
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_WR, 1, 1000);
    HAL_SPI_Transmit(&hspi1, PN532_SAM, 12, 1000);
    SS(1);
    
    if(PN532_RD_IRQ()!= HAL_OK)return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_ACK_BUF, 6,1000);
    
    if(PN532_ACK_BUF[2] != 0xFF || PN532_ACK_BUF[3] != 0x00) return HAL_ERROR;
    
    if(PN532_RD_IRQ()!= HAL_OK)return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_SAMC_RX_BUF, 9,1000);
    SS(1);
    
    if(PN532_SAMC_RX_BUF[5] == 0xD5 && PN532_SAMC_RX_BUF[6] == 0x15)
    {
        return HAL_OK;
    }
   
        return HAL_ERROR;

}


uint32_t PN532_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    GPIO_InitStruct.Mode= GPIO_MODE_INPUT;
    GPIO_InitStruct.Pin= PN532_IRQ_PIN;
    GPIO_InitStruct.Pull= GPIO_NOPULL;
    GPIO_InitStruct.Speed= GPIO_SPEED_FREQ_HIGH;
    
    HAL_GPIO_Init(PN532_IRQ_PORT, &GPIO_InitStruct);
    
    GPIO_InitStruct.Pin= PN532_SPI_SS_PIN;
    GPIO_InitStruct.Mode= GPIO_MODE_OUTPUT_PP;
    
    HAL_GPIO_Init(PN532_SPI_SS_PORT, &GPIO_InitStruct);
    
    
    GPIO_InitStruct.Pin= PN532_RST_PIN;
    HAL_GPIO_Init(PN532_RST_PORT, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(PN532_RST_PORT, PN532_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(100);
    
    HAL_GPIO_WritePin(PN532_RST_PORT, PN532_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(100);
    
    uint8_t PN532_ACK_BUF[6]={0};
    uint8_t PN532_RX_BUF[12]={0};
    const uint8_t PN532_Init_cmd[9]=
    {0x00, 0x00, 0xFF, 0x02, 0xFE, 0xD4, 0x02, 0x2A, 0x00};
    uint32_t PN532_Type=0;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_WR, 1, 1000);
    HAL_SPI_Transmit(&hspi1, PN532_Init_cmd, 9, 1000);
    SS(1);
    
    if(PN532_RD_IRQ()!=HAL_OK)return 0xAA;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_ACK_BUF, 6,1000);
    SS(1);
    
    if(PN532_ACK_BUF[2] != 0xFF || PN532_ACK_BUF[3] != 0x00)return 0xBB;
    
    if(PN532_RD_IRQ()!=HAL_OK)return 0xCC;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_RX_BUF, 12, 1000);
    SS(1);
    
    PN532_Type= ((PN532_RX_BUF[6]<<24)|(PN532_RX_BUF[7]<<16)|(PN532_RX_BUF[8]<<8)|PN532_RX_BUF[9]);
    
    if(PN532_Type!=0)
    {
        if (PN532_SAMC()==HAL_OK)
        {
            return PN532_Type;
        }
    }
    
    return 0xDD ;
}





HAL_StatusTypeDef PN532_ILPT(uint8_t *PN532_RX_BUF)
{
    uint8_t PN532_ILPT[11]=
    {0x00, 0x00, 0xFF, 0x04, 0xFC, 0xD4, 0x4A, 0x01, 0x00, 0xE1, 0x00};
    uint8_t PN532_ACK_BUF[6]={0};
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_WR, 1, 1000);
    HAL_SPI_Transmit(&hspi1, PN532_ILPT, 11, 1000);
    SS(1);
    
    if(PN532_RD_IRQ()!=HAL_OK)return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_ACK_BUF, 6, 1000);
    SS(1);
    
    if(PN532_ACK_BUF[2] != 0xFF || PN532_ACK_BUF[3] != 0x00)return HAL_ERROR;
    
    if(PN532_RD_IRQ()!=HAL_OK)return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_RX_BUF, 5, 1000);
    
    if((uint8_t)(PN532_RX_BUF[3]+PN532_RX_BUF[4])!=0)return HAL_ERROR;
    
    uint8_t len=PN532_RX_BUF[3]+2;
    HAL_SPI_Receive(&hspi1, PN532_RX_BUF, len, 1000);
    SS(1);
    
    return HAL_OK;
}


HAL_StatusTypeDef PN532_SMPR(uint8_t max_retries)
{
    uint8_t PN532_SMPR[13]= {0x00, 0x00, 0xFF, 0x06, 0xFA, 0xD4, 0x32, 0x05, 0xFF, 0x01, max_retries, 0x00, 0x00};
    uint8_t PN532_SMPR_DCS=0;
    uint8_t PN532_ACK_BUF[6]={0};
    uint8_t PN532_SMPR_RX_BUF[9]={0};
    
    for(uint8_t i=5;i<11;i++)
    {
        PN532_SMPR_DCS+= PN532_SMPR[i];
    }
    PN532_SMPR[11]=0xFF-(uint8_t)(PN532_SMPR_DCS)+1;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_WR, 1, 1000);
    HAL_SPI_Transmit(&hspi1, PN532_SMPR, 13, 1000);
    SS(1);
    
    if(PN532_RD_IRQ()!=HAL_OK) return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_ACK_BUF, 6, 1000);
    SS(1);
    
    if(PN532_ACK_BUF[2] != 0xFF || PN532_ACK_BUF[3] != 0x00) return HAL_ERROR;
    
    if(PN532_RD_IRQ()!=HAL_OK) return HAL_TIMEOUT;
    
    SS(0);
    SPI_Delay();
    HAL_SPI_Transmit(&hspi1, &PN532_Cmd_RD, 1, 1000);
    HAL_SPI_Receive(&hspi1, PN532_SMPR_RX_BUF, 9, 1000);
    SS(1);
    
    if(PN532_SMPR_RX_BUF[6]!=0x33|| PN532_SMPR_RX_BUF[7]!=0xF8) return HAL_ERROR;
    
    return HAL_OK;
}
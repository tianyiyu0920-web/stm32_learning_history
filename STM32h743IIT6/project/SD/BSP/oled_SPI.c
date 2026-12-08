#include    "oled_SPI.h"


SPI_HandleTypeDef   hspi1;
GPIO_InitTypeDef    GPIO_Init_Struct;

void SPI_Delay()
{
    volatile uint32_t i = 30;
    while(i--);
}

static uint8_t oled_init_cmds[25] = {
    0xAE, // 1. 关闭显示 (Sleep Mode)
    
    0xD5, // 2. 设置时钟分频因子/振荡频率
    0x80, //    [默认值] 分频1, 频率最高
    
    0xA8, // 3. 设置多路复用率 (Multiplex Ratio)
    0x3F, //    1/64 驱动 (对应 64 行全显示)
    
    0xD3, // 4. 设置显示偏移 (Display Offset)
    0x00, //    无偏移
    
    0x40, // 5. 设置显示开始行 (Display Start Line)
          //    从 RAM 的第 0 行开始读取显示
          
    0x8D, // 6. 核心：电荷泵设置 (Charge Pump Setting) ??最关键的一步
    0x14, //    0x14 代表开启电荷泵 (若不开启，屏幕无驱动电压，绝对不亮)
    
    0x20, // 7. 设置内存寻址模式 (Memory Addressing Mode)
    0x02, //    水平寻址模式 (方便后续整屏刷写)
    
    0xA1, // 8. 段重映射 (Segment Remap)
          //    0xA0左右反置, 0xA1正常 (配合 0xC8 实现顺时针 180 度翻转)
          
    0xC8, // 9. COM 输出扫描方向 (COM Output Scan Direction)
          //    0xC0上下反置, 0xC8正常
          
    0xDA, // 10. COM 硬件引脚配置 (COM Pins Hardware Configuration)
    0x12, //     针对 128x64 矩阵的交错引脚配置
    0x81, // 11. 对比度设置 (Contrast Control)
    0xCF, //     亮度值 (0x00~0xFF)，0xCF 是很亮但相对安全的亮度
    0xD9, // 12. 设置预充电周期 (Pre-charge Period)
    0xF1, //     提升面板驱动稳定性
    0xDB, // 13. VCOMH 电压倍率设置 (VCOMH Deselect Level)
    0x30, //     ~0.83 x VCC
    0xA4, // 14. 全局显示开启 (输出 RAM 中的内容)
    0xA6, // 15. 设置正常显示 (0xA6 正常显示, 0xA7 反白显示)
    0xAF, // 16. 开启显示 (Display ON) ??唤醒芯片

};

void SPI_Init()
{
    hspi1.Instance = SPI1;
    hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
    hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
    hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
    hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
    hspi1.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
    hspi1.Init.CRCPolynomial = 7;
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Init.Direction = SPI_DIRECTION_2LINES_TXONLY;
    hspi1.Init.FifoThreshold = SPI_FIFO_THRESHOLD_01DATA;
    hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
    hspi1.Init.IOSwap = SPI_IO_SWAP_DISABLE;
    hspi1.Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
    hspi1.Init.MasterKeepIOState = SPI_MASTER_KEEP_IO_STATE_ENABLE;
    hspi1.Init.MasterReceiverAutoSusp = SPI_MASTER_RX_AUTOSUSP_DISABLE;
    hspi1.Init.MasterSSIdleness = SPI_MASTER_SS_IDLENESS_00CYCLE;
    hspi1.Init.Mode = SPI_MODE_MASTER;
    hspi1.Init.NSS = SPI_NSS_SOFT;
    hspi1.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
    hspi1.Init.NSSPolarity = SPI_NSS_POLARITY_LOW;
    hspi1.Init.RxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
    hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
    hspi1.Init.TxCRCInitializationPattern = SPI_CRC_INITIALIZATION_ALL_ZERO_PATTERN;
    
    HAL_SPI_Init(&hspi1);
}


void HAL_SPI_MspInit(SPI_HandleTypeDef *hspi)
{
    __HAL_RCC_SPI1_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_Init_Struct.Mode = GPIO_MODE_AF_PP;
    GPIO_Init_Struct.Speed = GPIO_SPEED_FREQ_MEDIUM;
    GPIO_Init_Struct.Pull = GPIO_NOPULL;
    GPIO_Init_Struct.Alternate = GPIO_AF5_SPI1;
    
    GPIO_Init_Struct.Pin = SPI_MOSI_PIN;
    HAL_GPIO_Init(SPI_MOSI_PORT, &GPIO_Init_Struct);
    
    GPIO_Init_Struct.Pin = SPI_SCK_PIN;
    HAL_GPIO_Init(SPI_SCK_PORT, &GPIO_Init_Struct);
    
    GPIO_Init_Struct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init_Struct.Pin = DC_PIN;
    GPIO_Init_Struct.Alternate = 0;
    HAL_GPIO_Init(DC_PORT, &GPIO_Init_Struct);
    
    GPIO_Init_Struct.Pin = RES_PIN;
    HAL_GPIO_Init(RES_PORT, &GPIO_Init_Struct);
    
    GPIO_Init_Struct.Pin = CS_PIN;
    HAL_GPIO_Init(CS_PORT, &GPIO_Init_Struct);
}


void SPI_SendCmd(uint8_t cmd)
{
    uint8_t temp = cmd;
    DC(0);
    HAL_SPI_Transmit(&hspi1, &temp, 1, 1000);
}


void SPI_SendData(uint8_t Data)
{
    uint8_t temp = Data;
    DC(1);
    HAL_SPI_Transmit(&hspi1, &temp, 1, 1000);
}


void OLED_Init()
{
    SPI_Init();
    RES(0);
    HAL_Delay(10);
    RES(1);
    HAL_Delay(10);
    
    CS(0);
    for(uint8_t i=0; i<25; i++)
    {
        SPI_SendCmd(oled_init_cmds[i]);
    }
    CS(1);
    HAL_Delay(10);
    CS(0);
    for(uint8_t i=0;i<8;i++)
    {
        SPI_SendCmd(0xB0|i);
        SPI_SendCmd(0x00);
        SPI_SendCmd(0x10);
        for(uint8_t j=0;j<128;j++)
        {
            SPI_SendData(0x00);
        }
    }
}


void OLED_Clear(void)
{
    for (uint8_t page = 0; page < 8; page++)
    {
        SPI_SendCmd(0xB0 | page); // 设置页地址
        SPI_SendCmd(0x00);        // 设置列低地址 0
        SPI_SendCmd(0x10);        // 设置列高地址 0
        
        for (uint8_t col = 0; col < 128; col++)
        {
            SPI_SendData(0x00);   // 写入 0 清空
        }
    }
}


void OLED_WriteChar_0804(uint8_t *X, uint8_t *Y, uint8_t Char)
{
    uint8_t col = (*X)*4;
    uint8_t add_page = (0xB0|(*Y));
    uint8_t add_colL = (0x00|(col&0x0F));
    uint8_t add_colH = (0x10|((col&0xF0)>>4));
    uint8_t asc_array_nr = Char -' ';
    SPI_SendCmd(add_page);
    SPI_SendCmd(add_colL);
    SPI_SendCmd(add_colH);
    for(uint8_t i=0; i<4; i++)
    {
        SPI_SendData((uint8_t)oled_asc2_0804[asc_array_nr][i]);
    }
    (*X) += 1;
    if((*X)>31)
    {
        (*Y) += 1;
        *X = 0;
        if((*Y)>7)
        {
            *Y = 0;
        }
    }
}


void OLED_WriteChar_1608(uint8_t *X, uint8_t *Y, uint8_t Char)
{
    uint8_t col = (*X)*8;
    uint8_t add_page = (0xB0|((*Y)*2));
    uint8_t add_colL = (0x00|(col&0x0F));
    uint8_t add_colH = (0x10|((col&0xF0)>>4));
    uint8_t asc_array_nr = Char -' ';
    
    for(uint8_t i=0; i<2; i++)
    {
        SPI_SendCmd(add_page);
        SPI_SendCmd(add_colL);
        SPI_SendCmd(add_colH);
        for(uint8_t j=0; j<8; j++)
        {
            SPI_SendData(oled_asc2_1608[asc_array_nr][j+(i*8)]);
        }
        add_page ++;
    }
    (*X) +=1;
    if((*X)>15)
    {
        (*Y) +=1;
        *X = 0;
        if((*Y)>3)
        {
            *Y = 0;
        }
    }
    
}


void OLED_WriteString_1608(uint8_t *x, uint8_t *y, char* str)
{
    uint8_t i=0;
    while(str[i]!='\0')
    {
        if((*x)>15)
        {
            (*x)=0;
            (*y)++;
        }
        OLED_WriteChar_1608(x, y, str[i]);
        i++;
    }
}


void OLED_WriteNumber_DEC_1608(uint8_t *x, uint8_t *y, int32_t number)
{
    if(number!=0)
    {
        if(number< 0)
        {
            OLED_WriteChar_1608(x, y, '-');
            number = -number;
        }
        char number_string[10]={0};
        for(uint8_t i=0;i<10;i++)
        {
            number_string[i]=((number%10)+48);
            number=number/10;
        }
        uint8_t j=9;
        while(number_string[j]==48)
        {
            j--;
        }
        for(int i=j; i>=0;i--)
        {
            OLED_WriteChar_1608(x, y, number_string[i]);
        }
        
    }
    else
    {
        OLED_WriteChar_1608(x, y, '0');
    }
}


void OLED_WriteNumber_HEX_1608(uint8_t *x, uint8_t *y, uint32_t number)
{
    if(number!= 0)
    {
        OLED_WriteString_1608(x, y, "0x");
        char number_string[8]={0};
        for(uint8_t i=0; i<8; i++)
        {
            uint8_t asc2_number;
            if(number%16<10)
            {
                asc2_number= ((number%16)+'0');
            }
            else
            {
                asc2_number= ((number%16)-10+'A');
            }
            number_string[i]= asc2_number;
            number= number/16;
        }
        uint8_t j=7;
        while(number_string[j]=='0')
        {
            j--;
        }
        for(int i=j; i>=0; i--)
        {
            OLED_WriteChar_1608(x, y, number_string[i]);
        }
    }
    else
    {
        OLED_WriteChar_1608(x, y, '0');
    }
}
    

void OLED_WriteFloat_1608(uint8_t *x, uint8_t *y, float number)
{
    if(number<0)
    {
        OLED_WriteChar_1608(x, y, '-');
        number = -number;
    }
    int32_t Integer=(int32_t)number;
    uint32_t Decimal=(uint32_t)((number- Integer)*100.0+0.5);
    if (Decimal >= 100) 
    {
        Integer += 1;
        Decimal -= 100;
    }
    OLED_WriteNumber_DEC_1608(x, y, Integer);
    OLED_WriteChar_1608(x, y, '.');
    uint8_t j= (Decimal/10)+'0';
    OLED_WriteChar_1608(x, y, j);
    uint8_t k= (Decimal%10)+'0';
    OLED_WriteChar_1608(x, y, k);
}
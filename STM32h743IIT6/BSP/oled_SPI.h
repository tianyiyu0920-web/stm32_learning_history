#ifndef     _OLED_SPI_H
#define     _OLED_SPI_H
#include    "main.h"


#define     SPI_MOSI_PORT   GPIOA
#define     SPI_SCK_PORT    GPIOA
#define     DC_PORT         GPIOA
#define     RES_PORT        GPIOA
#define     CS_PORT         GPIOA


#define     SPI_MOSI_PIN    GPIO_PIN_7
#define     SPI_SCK_PIN     GPIO_PIN_5
#define     DC_PIN          GPIO_PIN_3
#define     RES_PIN         GPIO_PIN_2
#define     CS_PIN          GPIO_PIN_1


#define     DC(x)           (DC_PORT->BSRR = (DC_PIN<<(16*(!x))))
#define     RES(x)          (RES_PORT->BSRR = (RES_PIN<<(16*(!x))))
#define     CS(x)           (CS_PORT->BSRR = (CS_PIN<<(16*(!x))))


void SPI_Init();
void SPI_SendCmd(uint8_t cmd);
void SPI_SendData(uint8_t Data);
void OLED_Init();
void SPI_Delay();
void OLED_Clear();
void OLED_WriteChar_0804(uint8_t *X, uint8_t *Y, uint8_t Char);
void OLED_WriteChar_1608(uint8_t *X, uint8_t *Y, uint8_t Char);
void OLED_WriteString_1608(uint8_t *x, uint8_t *y, char* str);
void OLED_WriteNumber_DEC_1608(uint8_t *x, uint8_t *y, int32_t number);
void OLED_WriteNumber_HEX_1608(uint8_t *x, uint8_t *y, uint32_t number);
void OLED_WriteFloat_1608(uint8_t *x, uint8_t *y, float number);


#endif

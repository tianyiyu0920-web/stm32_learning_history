#ifndef _OLED_H
#define  _OLED_H
#include  "main.h"

#define I2C_SDA_PORT  GPIOB
#define I2C_SCL_PORT  GPIOB
#define I2C_SDA_PIN   GPIO_PIN_7
#define I2C_SCL_PIN   GPIO_PIN_6
#define I2C_SDA_WR(x)  do { \
                            if(x) { I2C_SDA_PORT->BSRR = I2C_SDA_PIN; } \
                            else  { I2C_SDA_PORT->BRR = I2C_SDA_PIN; } \
                        } while(0)

#define I2C_SCL_WR(x)  do { \
                            if(x) { I2C_SCL_PORT->BSRR = I2C_SCL_PIN; } \
                            else  { I2C_SCL_PORT->BRR = I2C_SCL_PIN ; } \
                        } while(0)
#define I2C_SCL_RD()   HAL_GPIO_ReadPin(I2C_SCL_PORT, I2C_SCL_PIN)
#define I2C_SDA_RD()   HAL_GPIO_ReadPin(I2C_SDA_PORT, I2C_SDA_PIN)
//#define I2C_SCL_RD()   (I2C_SCL_PORT-> IDR& I2C_SCL_PIN)
//#define I2C_SDA_RD()   (I2C_SDA_PORT-> IDR& I2C_SDA_PIN)
                        
void I2C_Delay();
uint8_t I2C_CallSlave (uint8_t add, uint8_t cmd);
uint8_t I2C_SendByte (uint8_t data);
void I2C_Stop(void);
void OLED_Init(void);
void OLED_Refresh(void);
void OLED_WritePoint(uint8_t x, uint8_t y);
void OLED_WriteChar(uint8_t* x, uint8_t* y, char c);
void asc2_array_mirror_init(void);
void OLED_WriteString(uint8_t *x, uint8_t *y, char* str);
void OLED_WriteNumber_DEC(uint8_t *x, uint8_t *y, int32_t number);
void OLED_WriteFloat(uint8_t *x, uint8_t *y, float number);
void OLED_WriteImage(uint8_t *pixelbyte);
void OLED_WriteGif(uint8_t *pixelbyte);
void OLED_Clear(void);
void OLED_WriteNumber_HEX(uint8_t *x, uint8_t *y, uint32_t number);
void OLED_WriteNumber_HEX8(uint8_t *x, uint8_t *y, uint8_t number);

extern uint8_t X;
extern uint8_t Y;

#endif

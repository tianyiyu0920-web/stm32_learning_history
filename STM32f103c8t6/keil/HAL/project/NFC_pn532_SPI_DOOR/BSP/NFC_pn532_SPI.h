#ifndef  _NFC_pn532_SPI_H
#define  _NFC_pn532_SPI_H
#include  "main.h"


#define PN532_SPI_SCK_PORT      GPIOA
#define PN532_SPI_MISO_PORT     GPIOA
#define PN532_SPI_MOSI_PORT     GPIOA
#define PN532_IRQ_PORT          GPIOB
#define PN532_SPI_SS_PORT       GPIOB
#define PN532_RST_PORT      GPIOB


#define PN532_SPI_SCK_PIN       GPIO_PIN_5
#define PN532_SPI_MISO_PIN      GPIO_PIN_6
#define PN532_SPI_MOSI_PIN      GPIO_PIN_7
#define PN532_IRQ_PIN           GPIO_PIN_11
#define PN532_SPI_SS_PIN        GPIO_PIN_15
#define PN532_RST_PIN           GPIO_PIN_0


#define SS(x)                   (PN532_SPI_SS_PORT->BSRR=(PN532_SPI_SS_PIN<<(16*(!(x)))))
#define PN532_Rd_IRQ()        ((PN532_IRQ_PORT->IDR & PN532_IRQ_PIN) ? 1 : 0)


void SPI_Delay();
HAL_StatusTypeDef PN532_RD_IRQ();
uint32_t PN532_Init(void);
HAL_StatusTypeDef PN532_ILPT(uint8_t *PN532_RX_BUF);
HAL_StatusTypeDef PN532_SAMC(void);
HAL_StatusTypeDef PN532_SMPR(uint8_t max_retries);


extern uint32_t Passwort[9];

#endif

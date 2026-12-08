#ifndef     _UART_H
#define     _UART_H
#include    "main.h"


#define     USART_RX_PORT        GPIOA
#define     USART_TX_PORT        GPIOA


#define     USART_RX_PIN         GPIO_PIN_10
#define     USART_TX_PIN         GPIO_PIN_9

#define     USART_RX_BUFFER_SIZE    1024
#define     EXECCODE_AREA           0x08009000

typedef struct __USART_RXCB
{
    uint32_t        size;
    uint8_t         usart_rx_buff[USART_RX_BUFFER_SIZE];
    uint8_t         *pusart_rx_buff;
    uint32_t        count;
    uint32_t        trxnow;
    uint32_t        trxbefore;
    uint8_t         RxClp_flag;
}USART_RXCBTypeDef;


extern UART_HandleTypeDef  husart1;
extern USART_RXCBTypeDef   usart1_rxcb;


void UART_Init(uint32_t baudrate);
void USART1_IRQHandler(void);
#endif

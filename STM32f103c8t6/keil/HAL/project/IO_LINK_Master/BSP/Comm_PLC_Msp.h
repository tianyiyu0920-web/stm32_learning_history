#ifndef     _COMM_PLC_MSP_H
#define     _COMM_PLC_MSP_H
#include    "main.h"
#include    "IO_Link_Msp.h"


#define     BUSY_LINE_PORT      GPIOB
#define     BUSY_LINE_PIN       GPIO_PIN_4
#define     BUSY_LINE(x)         (BUSY_LINE_PORT->BSRR = (BUSY_LINE_PIN<<(16*(!(x)))))


#define     CONNECT_PIN         GPIO_PIN_5
#define     CONNECT_PORT        GPIOB

#define     APPLYFRAME_SIZE     0x00000001U
#define     HARDWAREFRAME_SIZE  IO_LINK_HARDWARETABLE_SIZE
#define     OUTPUTFRAME_SIZE    (sizeof(IO_Link_Process_Frame_TypeDef))
#define     INPUTFRAME_SIZE     0x00000001U
#define     CHECKSTATUS_SIZE    0x00000004U


typedef enum
{
    IO_Link_Apply_Frame         =0x00U,
    IO_Link_Hardware_Frame      =0x01U,
    IO_Link_Output_Frame        =0x02U,
    IO_Link_Input_Frame         =0x03U,
    IO_Link_CheckStatus_Frame   =0x04U,
}IO_Link_Comm_State_TypeDef;


extern uint8_t                 Rx_Buff_PLC[512];


void DMA_Init();
void SPI_Init();
void UART_Init(const IO_Link_Port_HW_TypeDef *io_link_hw, uint32_t baudrate);
void Baudrate_Change(const IO_Link_Port_HW_TypeDef *io_link_hw, uint32_t baudrate);
void IO_Link_Send2Slave(const IO_Link_Port_HW_TypeDef *io_link, uint8_t *buff, uint16_t datalength);
void IO_Link_Expect2Slave(const IO_Link_Port_HW_TypeDef *io_link, uint8_t *buff, uint16_t datalength);
void IO_Link_Comm_Init();
void IO_Link_Expect(uint8_t *buff, uint16_t datalength);
void IO_Link_Transmit(uint8_t *Txbuff, uint8_t *Rxbuff, uint16_t datalength);

#endif

#ifndef     _IO_LINK_MSP_H
#define     _IO_LINK_MSP_H
#include    "main.h"

#define     MAX_PORT_COUNT                  0x00000002U
#define     HARDWARETABLE_EXIST_ADD         0x0800FC00
#define     HARDWARETABLE_FLASH_ADD         HARDWARETABLE_EXIST_ADD+4
#define     IO_LINK_HARDWARETABLE_SIZE      (sizeof(IO_Link_Master_Header_Config_TypeDef) + sizeof(IO_Link_Port_Config_TypeDef)*MAX_PORT_COUNT)


#define     PORT_DISABLE                    0x00U
#define     PORT_SDIO_INPUT                 0x01U
#define     PORT_SDIO_OUTPUT                0x02U
#define     PORT_IO_LINK                    0x03U
#define     COM1                            4800
#define     COM2                            38400
#define     COM3                            230400
#define     IO_SLAVE_WAKE_UP                0xAAAA5555U
#define     IO_REQUEST_DATA_FROM_SLAVE      0xFF0000FFU
#define     IO_REQUEST_VENDER_ID            0xFF0001FFU
#define     IO_REQUEST_DEVICE_ID            0xFF0002FFU
#define     SLAVE_WAKEUP_FRAME              0x77U


static inline void pack_u32_msb(uint8_t *buff, uint32_t data)
{
    buff[3] = (uint8_t)data;
    buff[2] = (uint8_t)(data>>8);
    buff[1] = (uint8_t)(data>>16);
    buff[0] = (uint8_t)(data>>24);
}


static inline uint32_t unpack_u32_msb(uint8_t*buff)
{
    return ((uint32_t)buff[0]<<24)|((uint32_t)buff[1]<<16)|((uint32_t)buff[2]<<8)|(uint32_t)buff[3];
}


static inline uint16_t unpack_u16_msb(uint8_t*buff)
{
    return (((uint16_t)buff[0]<<8)|(uint16_t)buff[1]);
}


typedef enum
{
    IO_Link_OK                  =0x00000000U,
    IO_Link_Error               =0x00000001U,
    IO_Link_Timeout             =0x00000002U,
    IO_Link_WrongPortCount      =0x00000003U,
    IO_Link_Flash_Error         =0x00000004U,
    IO_Link_Init_Error          =0x00000005U,
    IO_Link_Busy                =0x00000006U,
    IO_Link_Slave_Error         =0x00000007U,
    IO_Link_Slave_Timeout       =0x00000008U,
}IO_Link_State_TypeDef;


typedef struct
{
    uint8_t                     index;
    uint8_t                     mode;
    uint16_t                    vender_id;
    uint32_t                    device_id;
    uint8_t                     Rxbuff[32];
    uint8_t                     Txbuff[32];
    uint8_t                     io_data_length;
    volatile uint8_t            io_slave_return_flag;
    uint8_t                     io_slave_init_cp_flag;
    uint32_t                    scan_cycle;
}IO_Link_Port_Process_TypeDef;


typedef struct
{
    UART_HandleTypeDef          *UART;
    USART_TypeDef               *UART_Instance;
    DMA_HandleTypeDef           *DMA;
    DMA_Channel_TypeDef         *DMA_Instance;
    GPIO_TypeDef                *Port;
    uint32_t                    Connect_Pin;
    uint32_t                    Digital_Pin;
    uint32_t                    Analog_Rx_Pin;
    uint32_t                    Analod_Tx_Pin;
}IO_Link_Port_HW_TypeDef;


typedef struct
{
    uint8_t                     *pxbuff_head;
    uint32_t                    size;
    uint32_t*                   Flash_Add;
    uint32_t*                   HW_Init_Flag;
    uint32_t                    IO_Link_Status;
}IO_Link_HarewareTable_Handle;


#pragma pack(1)
typedef struct
{
    uint8_t                     port_mode;
    uint16_t                    vender_id;
    uint32_t                    device_id;
    uint8_t                     pd_in_length;
    uint8_t                     pd_out_length;
    uint8_t                     scan_cycle;
    uint16_t                    reserved;
}IO_Link_Port_Config_TypeDef;
#pragma pack()


#pragma pack(1)
typedef struct
{
    uint8_t                     master_index;
    uint8_t                     port_totalcount;
    uint16_t                    reserved;
}IO_Link_Master_Header_Config_TypeDef;
#pragma pack()


#pragma pack(1)
typedef struct
{
    uint8_t     pd_out[MAX_PORT_COUNT][32];
    uint8_t     pd_in[MAX_PORT_COUNT][32];
    uint8_t     port_mode[MAX_PORT_COUNT];
    uint8_t     port_status[MAX_PORT_COUNT];
}IO_Link_Process_Frame_TypeDef;
#pragma pack()


IO_Link_State_TypeDef IO_Link_Hardware_memset();
IO_Link_State_TypeDef IO_Link_Hardware_Flash_Update();
void IO_Link_Pin_Mapping();
void IO_Link_Set_SDIO_Input(IO_Link_Port_Process_TypeDef *IO_Link_Port, IO_Link_Port_HW_TypeDef *IO_Link_HW);
void IO_Link_Set_SDIO_Output(IO_Link_Port_Process_TypeDef *IO_Link_Port, IO_Link_Port_HW_TypeDef *IO_Link_HW);
IO_Link_State_TypeDef IO_Link_Set_IO_Mode(IO_Link_Port_Process_TypeDef *io_link, const IO_Link_Port_HW_TypeDef *io_link_hw);
void IO_Link_Input_Capture(IO_Link_Port_Process_TypeDef* io_link, const IO_Link_Port_HW_TypeDef *io_link_hw);
void IO_Link_Fault();


extern GPIO_InitTypeDef        GPIO_IO_Link_Msp_Struct;
extern IO_Link_Port_Process_TypeDef               IO_Link_Port_Pool[MAX_PORT_COUNT];
extern const IO_Link_Port_HW_TypeDef IO_Link_Port_HW_Pool[MAX_PORT_COUNT];
extern IO_Link_HarewareTable_Handle            hioht;
extern IO_Link_Process_Frame_TypeDef                                           IO_Link_Process_Frame;
#endif

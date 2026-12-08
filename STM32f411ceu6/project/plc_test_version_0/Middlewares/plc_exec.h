#ifndef     _PLC_EXEC_H
#define     _PLC_EXEC_H
#include    "main.h"


#define     plc_input_port          GPIOA
#define     plc_output_port         GPIOB


#define     plc_input_pin_0         GPIO_PIN_0
#define     plc_input_pin_1         GPIO_PIN_1
#define     plc_input_pin_2         GPIO_PIN_2
#define     plc_input_pin_3         GPIO_PIN_3
#define     plc_input_pin_4         GPIO_PIN_4
#define     plc_input_pin_5         GPIO_PIN_5
#define     plc_input_pin_6         GPIO_PIN_6
#define     plc_input_pin_7         GPIO_PIN_7
#define     plc_output_pin_0        GPIO_PIN_0
#define     plc_output_pin_1        GPIO_PIN_1
#define     plc_output_pin_2        GPIO_PIN_2
#define     plc_output_pin_3        GPIO_PIN_3
#define     plc_output_pin_4        GPIO_PIN_4
#define     plc_output_pin_5        GPIO_PIN_5
#define     plc_output_pin_6        GPIO_PIN_6
#define     plc_output_pin_7        GPIO_PIN_7

#define     plc_read_input(x)       ((plc_input_port->IDR&(1U<<(x)))?1:0)

#define     EXECCODE_AREA           0x08060004
#define     PROGRAMM_EXIST_FLAG     0x08060000

#define     LD                      0x00
#define     OR                      0x01
#define     AND                     0x02
#define     NOT                     0x03
#define     ANN                     0x04
#define     ORN                     0x05
#define     OUT                     0xFE
#define     END                     0xFF


void plc_Init();
void input_capture();
HAL_StatusTypeDef programm_update();
void plc_execute();
void output_generate();


extern uint8_t *Code_Exist_Flag;
extern uint8_t input[8];
extern uint8_t output[8];
#endif

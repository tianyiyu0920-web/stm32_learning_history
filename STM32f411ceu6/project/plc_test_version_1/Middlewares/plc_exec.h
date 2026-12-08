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


#define     EXECCODE_AREA_1         0x08040008
#define     PC_1                    0x08040004
#define     PROGRAMM_EXIST_FLAG_1   0x08040000
#define     EXECCODE_AREA_2         0x08060008
#define     PC_2                    0x08060004
#define     PROGRAMM_EXIST_FLAG_2   0x08060000

void plc_Init();
void plc_task(PLC_VM_Context *vm);
HAL_StatusTypeDef programm_update(uint32_t Program_Flash_ADD);


extern uint8_t *Code_Exist_Flag;
#endif

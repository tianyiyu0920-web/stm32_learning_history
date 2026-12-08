#ifndef     _KEYBOARD_H
#define     _KEYBOARD_H
#include    "main.h"


#define     KEYBOARD_PORT           GPIOA
#define     KEYBOARD_O_PIN_0        GPIO_PIN_0
#define     KEYBOARD_O_PIN_1        GPIO_PIN_1
#define     KEYBOARD_O_PIN_2        GPIO_PIN_2
#define     KEYBOARD_O_PIN_3        GPIO_PIN_3
#define     KEYBOARD_I_PIN_0        GPIO_PIN_4
#define     KEYBOARD_I_PIN_1        GPIO_PIN_5
#define     KEYBOARD_I_PIN_2        GPIO_PIN_6
#define     KEYBOARD_I_PIN_3        GPIO_PIN_7


#define     KEY_0000                0x0
#define     KEY_0001                0x1
#define     KEY_0010                0x2
#define     KEY_0011                0x3
#define     KEY_SHIFT               0x4
#define     KEY_0101                0x5
#define     KEY_0110                0x6
#define     KEY_0111                0x7
#define     KEY_NUM                 0x8
#define     KEY_1001                0x9
#define     KEY_1010                0xA
#define     KEY_1011                0xB
#define     KEY_WORT_N_Z            0xC
#define     KEY_1101                0xD
#define     KEY_1110                0xE
#define     KEY_1111                0xF


#define     KEY_MODIFIER_MASK       0xEEEF

typedef struct
{
    uint8_t CNT;
    uint16_t Modifier_Flag;
    uint8_t Key_Value;
    uint16_t Key_Press;
    uint16_t Key_Release;
    uint16_t Key_Lock;
    uint8_t Key_Ram[2];
}Keyboard_TypeDef;


void Keyboard_Init();
void Keyboard_Scan();
void Keyboard_Transfer();
#endif

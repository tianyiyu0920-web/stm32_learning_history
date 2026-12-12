#ifndef     _CAN_H
#define     _CAN_H
#include    "main.h"


void CAN_Init();
void CAN_Transimit(uint32_t ID, uint8_t len, uint8_t* buf);
uint32_t CAN_Receive(uint8_t *buf);


#endif

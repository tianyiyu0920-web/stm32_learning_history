#ifndef     _MONITOR_H
#define     _MONITOR_H
#include    "main.h"


//uint8_t Monitor_Ram[8][128] = 
//{
//    [0][0] = 0xFF,
//    [0][1] = 0xFF,
//    [0][2] = 0xFF,
//    [0][3] = 0xFF,
//    [0][4] = 0xFF,
//    [0][5] = 0xFF,
//    [0][6] = 0xFF,
//    [0][7] = 0xFF,
//    [1][0] = 0xFF,
//    [1][1] = 0xFF,
//    [1][2] = 0xFF,
//    [1][3] = 0xFF,
//    [1][4] = 0xFF,
//    [1][5] = 0xFF,
//    [1][6] = 0xFF,
//    [1][7] = 0xFF,
//};


typedef struct
{
    uint8_t *pmonitor;
}Monitor_CTR_TypeDef;


void Monitor_Print();
#endif

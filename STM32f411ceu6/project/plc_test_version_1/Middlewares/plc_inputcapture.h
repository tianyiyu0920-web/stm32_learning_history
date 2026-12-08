#ifndef     PLC_INPUTCAPTURE_H
#define     PLC_INPUTCAPTURE_H
#include    "main.h"


#define     plc_read_input(x)       ((plc_input_port->IDR&(1U<<(x)))?1:0)


void input_capture();




#endif

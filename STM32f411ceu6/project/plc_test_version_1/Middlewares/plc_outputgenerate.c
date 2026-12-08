#include    "plc_outputgenerate.h"


void output_generate()
{
    uint32_t BSRR_buff = 0;
    for(uint8_t i=0;i<2;i++)
    {
        BSRR_buff |= ((1U<<i)<<(16*(!output[i])));
    }
    plc_output_port->BSRR = BSRR_buff;
}
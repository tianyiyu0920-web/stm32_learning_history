#include    "plc_inputcapture.h"

void input_capture()
{
    static uint8_t count[8] = {0};
    static uint8_t trigger_flag[8] = {0};
    for(uint8_t i=0;i<8;i++)
    {
        uint8_t current_level = plc_read_input(i);
        if(current_level != input[i])
        {
            count[i] ++;
            if(count[i]>=3)
            {
                input[i] = current_level;
                count[i] = 0;
            }
        }
        else
        {
            count[i] = 0;
        }
    }
}
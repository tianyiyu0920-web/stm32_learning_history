#include "main.h"
#include "clk.h"
#include "led.h"
#include "key.h"

int main(void)
{
    rcc_init();
    led_init();
    key_init();
    while(1)
    {
        uint8_t reval = 0;
        reval = key_scan_blocking();
        if(reval & KEY_0)led_0(0);
        else if(reval & KEY_1)led_0(1);
        else if(reval & KEY_2)led_1(0);
        else if(reval & KEY_UP)led_1(1);
    }
}
#include "main.h"
#include "clk.h"
#include "led.h"
#include "key.h"
#include "systick.h"

int main(void)
{
    rcc_init();
    led_init();
    key_init();
    systick_config(15U);
    uint8_t state = 0;
    while(1)
    {
        led_0(state);
        tick_delay_ms(500);
        state = !state;
    }
}


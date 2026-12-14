#include "main.h"
#include "clk.h"
#include "delay_time2.h"
#include "oled.h"
#include "led.h"
#include "key.h"
#include "flash_internal.h"
#include "spi_pn532.h"

#define LAST_SECTION_ADD    0x0800FC00U

uint32_t find_tail(uint32_t add)
{
    uint8_t *p_find = (uint8_t *)add;
    uint32_t count = 0;
    while(*p_find != 0xffU)
    {
        count ++;
        p_find ++;
    }
    return count;
}

int main(void)
{
    HAL_Init();
    rcc_init();
    delay_time2_init(72);
    OLED_Init();
    led_init();
    key_init(key_mode_block);
    pn532_init();
    LED(1);
    pn532_command_blocking(SAM_Configuration, 12);
    uint8_t x=0,y=0;
    while(1)
    {
        pn532_command_noblocking(InListPassiveTarget, 11);
        if(pn532_state_global == PN532_PAYLOAD_VALID)
        {
            if(pn532_rx_buff[2] == 1)
            {
                x=0;
                y=0;
                OLED_Clear();
                for(uint8_t i=0;i<12;i++)
                {
                    OLED_WriteNumber_HEX(&x,&y,pn532_rx_buff[i]);
                    OLED_WriteChar(&x,&y,' ');
                }
            }
            pn532_state_global = PN532_IDLE;
        }        
    }
}
#include "main.h"
#include "clk.h"
#include "delay_time2.h"
#include "oled.h"
#include "led.h"
#include "key.h"
#include "flash_internal.h"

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
    uint32_t count = find_tail(LAST_SECTION_ADD);
    uint16_t data = 0;
    uint8_t x = 0, y = 0;
    OLED_WriteString(&x, &y, "Total_Found:");
    OLED_WriteNumber_DEC(&x, &y, count);
    uint32_t add_program = LAST_SECTION_ADD + count;
    while(1)
    {
        uint32_t KEY_STATE = key_scan();
        switch(KEY_STATE)
        {
            case KEY_PRESS_TIP:
                LED(1);
                delay_time2_ms(500);
                flash_programming(add_program, &data, 1);
                add_program += 2;
                data += 1;
                LED(0);
                break;
            case KEY_PRESS_HOLD:
                flash_erase_single_sector(LAST_SECTION_ADD);
                led_blink(5);
                break;
            default:
                break;
        }
    }
}
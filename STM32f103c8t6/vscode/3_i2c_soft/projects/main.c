#include "main.h"
#include "clk.h"
#include "delay_time2.h"
#include "oled.h"


int main(void)
{
    rcc_init();
    delay_time2_init(72);
    OLED_Init();
    RCC->APB2ENR |= (1U << 4);
    __HAL_RCC_GPIOC_CLK_ENABLE();

    GPIO_InitTypeDef gpio_init_struct = {0};

    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pin = GPIO_PIN_13;
    gpio_init_struct.Pull = GPIO_NOPULL;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &gpio_init_struct);

    uint8_t x=0,y=0;
    OLED_WriteString(&x,&y,"I'm stm32F103c8t6");

    while(1)
    {
        delay_time2_ms(500);
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    }
}
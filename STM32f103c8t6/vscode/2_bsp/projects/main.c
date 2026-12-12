#include "main.h"
#include "clk.h"

int main(void)
{
    rcc_init();
    /* enable RCC_GPIOC */
    RCC->APB2ENR |= (1U << 4);
    /*GPIOC->CRH &= ~(0xFU << 20);
    GPIOC->CRH |= (1U << 20);
    GPIOC->ODR &= ~(1U << 13);*/

    GPIO_InitTypeDef gpio_init_struct = {0};
    
    gpio_init_struct.Mode = GPIO_MODE_OUTPUT_PP;
    gpio_init_struct.Pin = GPIO_PIN_13;
    gpio_init_struct.Pull = GPIO_NOPULL;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOC, &gpio_init_struct);

    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

    while(1);
}
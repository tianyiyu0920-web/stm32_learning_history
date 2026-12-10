#include "led.h"

void led_init(void)
{
    /* init led0 pin-map PF9*/
    /* enable RCC_GPIOF*/
    RCC->AHB1ENR |= (1U << 5);
    GPIOF->ODR |= (1U << 9);    // idle (turn-off)state 1
    GPIOF->MODER &= ~(3U << 18);
    GPIOF->MODER |= (1U << 18); // set PF9 output
    GPIOF->OSPEEDR &= ~(3U << 18);
    GPIOF->OSPEEDR |= (1U << 18);  // set PF9 SPEED medium
    /* config led1 pin map PF10 */
    GPIOF->ODR &= ~(1U << 10);  // idle (turn-off)state 1
    GPIOF->MODER &= ~(3U << 20);
    GPIOF->MODER |= (1U << 20); // set PF9 output
    GPIOF->OSPEEDR &= ~(3U << 20);
    GPIOF->OSPEEDR |= (1U << 20);  // set PF9 SPEED medium
}
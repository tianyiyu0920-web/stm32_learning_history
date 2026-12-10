#include "key.h"

void key_init(void)
{
    /* enable RCC GPIOA GPIOE */
    RCC->AHB1ENR |= (1U << 4) | (1U << 0);
    /* config PA0 input pull-down speed medium*/
    GPIOA->PUPDR &= ~(3U << 0);
    GPIOA->PUPDR |= (2U << 0);
    GPIOA->MODER &= ~(3U << 0);
    GPIOA->OSPEEDR &= ~(3U << 0);
    GPIOA->OSPEEDR |= (1U << 0);
    /* config PE234 input pull-up speed medium*/
    GPIOE->PUPDR &= ~(0x3fU << 4);
    GPIOE->PUPDR |= (1U << 4) | (1U << 6) | (1U << 8);
    GPIOE->MODER &= ~(0x3fU << 4);
    GPIOE->OSPEEDR &= ~(0x3fU << 4);
    GPIOE->OSPEEDR |= (1U << 4) | (1U << 6) | (1U << 8);
}

uint8_t key_scan_blocking(void)
{
    uint8_t state = 0;
    while((((GPIOA->IDR >> 0) & 1U) == 0) &&
          (((GPIOE->IDR >> 2) & 1U) == 1) &&
          (((GPIOE->IDR >> 3) & 1U) == 1) &&
          (((GPIOE->IDR >> 4) & 1U) == 1));
    if(((GPIOA->IDR >> 0) & 1U) == 1)state |= KEY_UP;
    else if(((GPIOE->IDR >> 2) & 1U) == 0)state |= KEY_2;
    else if(((GPIOE->IDR >> 3) & 1U) == 0)state |= KEY_1;
    else if(((GPIOE->IDR >> 4) & 1U) == 0)state |= KEY_0;
    return state;
}
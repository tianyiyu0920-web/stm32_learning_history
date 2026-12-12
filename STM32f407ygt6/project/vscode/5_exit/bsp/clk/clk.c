#include "clk.h"

void rcc_init(void)
{
    RCC->APB2ENR |= (1U << 14); // enable system config clk
    RCC->APB1ENR |= (1U << 28); // Power interface clock enable
    PWR->CR |= (1U << 14);      // Regulator voltage scaling output selection Scale 1 mode (default value at reset)
    RCC->CR |= (1U << 16);      // enable HSE
    while(((RCC->CR >> 17) & 1U) ==  0); // wait till HSE ready
    /* division factor for USB OTG = 7 (336/7=48Mhz)
       clock source = HSE
       division factor for main system clock = 2 (336/2=168Mhz)
       multiplication factor for VCO = 336 (1*336=336Mhz)
       Division factor for the main PLL (PLL) and audio PLL (PLLI2S) = 25 (8/8=1Mhz)*/
    RCC->PLLCFGR = (7U << 24) | (1U << 22) | (0U << 16) | (336U << 6) | (8U << 0);
    /* set prescaler AHB APB1(low) APB2(high) */
    RCC->CFGR &= ~((7U << 13) | (7U << 10) | (0xfU << 4));
    RCC->CFGR |= (4U << 13) | (5U << 10) | (0 << 4);
    /* enable pll */
    RCC->CR |= (1U << 24);
    while(((RCC->CR >> 25) & 1U) == 0);
    /* set flash access latency = 5 enable prefetch I- D-Cache(bit8,9,10)*/
    FLASH->ACR &= ~(7U << 0);
    FLASH->ACR |= (5U << 0) | (7U << 8);
    /* set pll as system-clk */
    RCC->CFGR &= ~(3U << 0);
    RCC->CFGR |= (2U << 0);
    while(((RCC->CFGR >> 2) & 3U) != 2U);
}
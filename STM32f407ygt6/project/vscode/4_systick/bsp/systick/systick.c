#include "systick.h"
#include "system_stm32f4xx.h"

volatile uint32_t uwTick = 0;

/* Range tickpriority 0-15 */
uint8_t systick_config(uint32_t tickpriority)
{
    SystemCoreClockUpdate();
    if(SysTick_Config(SystemCoreClock / TICK_DEFAULT) > 0U)return 1;
    /* SystemClock is a global_Variable provided by "system_stm32f4xx.h"
       it´s the System_clk_freq(unit_hz)
       the SystemCoreClock should not greater than 2^24  
       hier systick_config set the SYST_RVR
       and SYST_INT priority as 15
       set SYST_CVR 0 SYST_CSR CLKSOURCE TICKINT flag and enable 
       Systick */
    if(tickpriority < (1U << __NVIC_PRIO_BITS))
    {
        /* we set all 4 bit as Group priority bits*/
        SCB->SHP[((SysTick_IRQn) & 0xFUL)-4UL] = (uint8_t)((tickpriority << (8U - __NVIC_PRIO_BITS)) & (uint32_t)0xFFUL);
    }else return 1;
    return 0;
}

void SysTick_Handler(void)
{
    uwTick ++;
}

uint32_t get_tick(void)
{
    return uwTick;
}

void tick_delay_ms(uint32_t ms)
{
    uint32_t tick = get_tick();
    while((get_tick() - tick) < ms);
}
#include        "IWDG.h"


IWDG_HandleTypeDef      hiwdg;


void IWDG_Init(uint8_t Pre, uint16_t ARR)
{
    hiwdg.Instance = IWDG;
    hiwdg.Init.Prescaler = Pre;
    hiwdg.Init.Reload = ARR;
    
    HAL_IWDG_Init(&hiwdg);
}


void IWDG_Feed(void)
{
    HAL_IWDG_Refresh(&hiwdg);
}
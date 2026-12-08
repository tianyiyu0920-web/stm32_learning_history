#include    "keyboard.h"
#include    "delay_tim2.h"


TIM_HandleTypeDef   htim4;
GPIO_InitTypeDef    GPIO_KB_Init_Struct;
Keyboard_TypeDef    Keyboard_Struct;
volatile uint8_t Period_Count = 0;


void TIM_Init()
{
    __HAL_RCC_TIM4_CLK_ENABLE();
    htim4.Instance = TIM4;
    htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim4.Init.Period = 15;
    htim4.Init.Prescaler = 65535;
    htim4.Init.RepetitionCounter = 0;
    
    HAL_TIM_Base_Init(&htim4);
//    HAL_NVIC_EnableIRQ(TIM4_IRQn);
//    HAL_NVIC_SetPriority(TIM4_IRQn,2,0);
    HAL_TIM_Base_Start(&htim4);
}


void TIM4_IRQHandler()
{
    HAL_TIM_IRQHandler(&htim4);
}





void Keyboard_Init()
{
    TIM_Init();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    
    GPIO_KB_Init_Struct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_KB_Init_Struct.Pull = GPIO_PULLUP;
    GPIO_KB_Init_Struct.Speed = GPIO_SPEED_FREQ_HIGH;
    GPIO_KB_Init_Struct.Pin = KEYBOARD_O_PIN_0|KEYBOARD_O_PIN_1|KEYBOARD_O_PIN_2|KEYBOARD_O_PIN_3;
    HAL_GPIO_Init(KEYBOARD_PORT, &GPIO_KB_Init_Struct);
    
    
    GPIO_KB_Init_Struct.Mode = GPIO_MODE_INPUT;
    GPIO_KB_Init_Struct.Pull = GPIO_PULLUP;
    GPIO_KB_Init_Struct.Pin = KEYBOARD_I_PIN_0|KEYBOARD_I_PIN_1|KEYBOARD_I_PIN_2|KEYBOARD_I_PIN_3;
    HAL_GPIO_Init(KEYBOARD_PORT, &GPIO_KB_Init_Struct);
}


void Keyboard_Scan()
{
    uint32_t CNT_H = 0;
    uint32_t CNT_L = 0;
    uint32_t Shift = 0;
    Keyboard_Struct.CNT = TIM4->CNT;
    Keyboard_Struct.CNT <<= 4;
    Keyboard_Struct.CNT >>= 4;
    CNT_H = ((Keyboard_Struct.CNT & 0x0C)>>2);
    
    CNT_L = Keyboard_Struct.CNT & 0x03;
    Shift = (1<<CNT_H);
    KEYBOARD_PORT->BSRR = 0x0000FFFF;
    KEYBOARD_PORT->BSRR = (Shift<<16);
    Shift = (1<<(CNT_L+4));
    delay_us(5);
    if(!((KEYBOARD_PORT->IDR) & Shift))
    {
        Keyboard_Struct.Key_Press |= (1<<Keyboard_Struct.CNT);
    }
    else
    {
        Keyboard_Struct.Key_Lock &= ~(Keyboard_Struct.Key_Press & (1<<Keyboard_Struct.CNT));
        Keyboard_Struct.Key_Press &= ~(1<<Keyboard_Struct.CNT);
    }
}


void Keyboard_Transfer()
{
    uint16_t temp = (Keyboard_Struct.Key_Press & KEY_MODIFIER_MASK);
    Keyboard_Struct.Modifier_Flag = (Keyboard_Struct.Key_Press & (~KEY_MODIFIER_MASK));
    uint8_t count = 0;
    while(temp >>=1)
    {
        count ++;
    }
    if(!Keyboard_Struct.Key_Lock && (Keyboard_Struct.Key_Press & KEY_MODIFIER_MASK))
    {
        switch(Keyboard_Struct.Modifier_Flag)
        {
            case(0x0000):
                switch(count)
                {
                    case(KEY_0000):
                        Keyboard_Struct.Key_Ram[1] = 'a';
                        break;
                    case(KEY_0001):
                        Keyboard_Struct.Key_Ram[1] = 'b';
                        break;
                    case(KEY_0010):
                        Keyboard_Struct.Key_Ram[1] = 'c';
                        break;
                    case(KEY_0011):
                        Keyboard_Struct.Key_Ram[1] = 'd';
                        break;
                    case(KEY_0101):
                        Keyboard_Struct.Key_Ram[1] = 'e';
                        break;
                    case(KEY_0110):
                        Keyboard_Struct.Key_Ram[1] = 'f';
                        break;
                    case(KEY_0111):
                        Keyboard_Struct.Key_Ram[1] = 'g';
                        break;
                    case(KEY_1001):
                        Keyboard_Struct.Key_Ram[1] = 'h';
                        break;
                    case(KEY_1010):
                        Keyboard_Struct.Key_Ram[1] = 'i';
                        break;
                    case(KEY_1011):
                        Keyboard_Struct.Key_Ram[1] = 'j';
                        break;
                    case(KEY_1101):
                        Keyboard_Struct.Key_Ram[1] = 'k';
                        break;
                    case(KEY_1110):
                        Keyboard_Struct.Key_Ram[1] = 'l';
                        break;
                    case(KEY_1111):
                        Keyboard_Struct.Key_Ram[1] = 'm';
                        break;
                }
                break;
            case(0x0010):
                switch(count)
                {
                    case(KEY_0000):
                        Keyboard_Struct.Key_Ram[1] = 'A';
                        break;
                    case(KEY_0001):
                        Keyboard_Struct.Key_Ram[1] = 'B';
                        break;
                    case(KEY_0010):
                        Keyboard_Struct.Key_Ram[1] = 'C';
                        break;
                    case(KEY_0011):
                        Keyboard_Struct.Key_Ram[1] = 'D';
                        break;
                    case(KEY_0101):
                        Keyboard_Struct.Key_Ram[1] = 'E';
                        break;
                    case(KEY_0110):
                        Keyboard_Struct.Key_Ram[1] = 'F';
                        break;
                    case(KEY_0111):
                        Keyboard_Struct.Key_Ram[1] = 'G';
                        break;
                    case(KEY_1001):
                        Keyboard_Struct.Key_Ram[1] = 'H';
                        break;
                    case(KEY_1010):
                        Keyboard_Struct.Key_Ram[1] = 'I';
                        break;
                    case(KEY_1011):
                        Keyboard_Struct.Key_Ram[1] = 'J';
                        break;
                    case(KEY_1101):
                        Keyboard_Struct.Key_Ram[1] = 'K';
                        break;
                    case(KEY_1110):
                        Keyboard_Struct.Key_Ram[1] = 'L';
                        break;
                    case(KEY_1111):
                        Keyboard_Struct.Key_Ram[1] = 'M';
                        break;
                }
                break;
            case(0x1000):
                switch(count)
                {
                    case(KEY_0000):
                        Keyboard_Struct.Key_Ram[1] = 'n';
                        break;
                    case(KEY_0001):
                        Keyboard_Struct.Key_Ram[1] = 'o';
                        break;
                    case(KEY_0010):
                        Keyboard_Struct.Key_Ram[1] = 'p';
                        break;
                    case(KEY_0011):
                        Keyboard_Struct.Key_Ram[1] = 'q';
                        break;
                    case(KEY_0101):
                        Keyboard_Struct.Key_Ram[1] = 'r';
                        break;
                    case(KEY_0110):
                        Keyboard_Struct.Key_Ram[1] = 's';
                        break;
                    case(KEY_0111):
                        Keyboard_Struct.Key_Ram[1] = 't';
                        break;
                    case(KEY_1001):
                        Keyboard_Struct.Key_Ram[1] = 'u';
                        break;
                    case(KEY_1010):
                        Keyboard_Struct.Key_Ram[1] = 'v';
                        break;
                    case(KEY_1011):
                        Keyboard_Struct.Key_Ram[1] = 'w';
                        break;
                    case(KEY_1101):
                        Keyboard_Struct.Key_Ram[1] = 'x';
                        break;
                    case(KEY_1110):
                        Keyboard_Struct.Key_Ram[1] = 'y';
                        break;
                    case(KEY_1111):
                        Keyboard_Struct.Key_Ram[1] = 'z';
                        break;
                }
                break;
            case(0x0100):
                switch(count)
                {
                    case(KEY_0000):
                        Keyboard_Struct.Key_Ram[1] = '\b';
                        break;
                    case(KEY_0001):
                        Keyboard_Struct.Key_Ram[1] = '1';
                        break;
                    case(KEY_0010):
                        Keyboard_Struct.Key_Ram[1] = '2';
                        break;
                    case(KEY_0011):
                        Keyboard_Struct.Key_Ram[1] = '3';
                        break;
                    case(KEY_0101):
                        Keyboard_Struct.Key_Ram[1] = '4';
                        break;
                    case(KEY_0110):
                        Keyboard_Struct.Key_Ram[1] = '5';
                        break;
                    case(KEY_0111):
                        Keyboard_Struct.Key_Ram[1] = '6';
                        break;
                    case(KEY_1001):
                        Keyboard_Struct.Key_Ram[1] = '7';
                        break;
                    case(KEY_1010):
                        Keyboard_Struct.Key_Ram[1] = '8';
                        break;
                    case(KEY_1011):
                        Keyboard_Struct.Key_Ram[1] = '9';
                        break;
                    case(KEY_1101):
                        Keyboard_Struct.Key_Ram[1] = '0';
                        break;
                    case(KEY_1110):
                        Keyboard_Struct.Key_Ram[1] = '.';
                        break;
                    case(KEY_1111):
                        Keyboard_Struct.Key_Ram[1] = ' ';
                        break;
                }
                break;
            case(0x1010):
                switch(count)
                {
                    case(KEY_0000):
                        Keyboard_Struct.Key_Ram[1] = 'N';
                        break;
                    case(KEY_0001):
                        Keyboard_Struct.Key_Ram[1] = 'O';
                        break;
                    case(KEY_0010):
                        Keyboard_Struct.Key_Ram[1] = 'P';
                        break;
                    case(KEY_0011):
                        Keyboard_Struct.Key_Ram[1] = 'Q';
                        break;
                    case(KEY_0101):
                        Keyboard_Struct.Key_Ram[1] = 'R';
                        break;
                    case(KEY_0110):
                        Keyboard_Struct.Key_Ram[1] = 'S';
                        break;
                    case(KEY_0111):
                        Keyboard_Struct.Key_Ram[1] = 'T';
                        break;
                    case(KEY_1001):
                        Keyboard_Struct.Key_Ram[1] = 'U';
                        break;
                    case(KEY_1010):
                        Keyboard_Struct.Key_Ram[1] = 'V';
                        break;
                    case(KEY_1011):
                        Keyboard_Struct.Key_Ram[1] = 'W';
                        break;
                    case(KEY_1101):
                        Keyboard_Struct.Key_Ram[1] = 'X';
                        break;
                    case(KEY_1110):
                        Keyboard_Struct.Key_Ram[1] = 'Y';
                        break;
                    case(KEY_1111):
                        Keyboard_Struct.Key_Ram[1] = 'Z';
                        break;
                }
                break;
        }
        Keyboard_Struct.Key_Ram[0] = 1;
        Keyboard_Struct.Key_Lock |= (Keyboard_Struct.Key_Press & KEY_MODIFIER_MASK);
    }
}
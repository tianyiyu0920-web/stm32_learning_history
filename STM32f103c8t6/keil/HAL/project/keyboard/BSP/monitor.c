#include    "monitor.h"
#include    "oled.h"
#include    "keyboard.h"
#include    "oledfont.h"


extern const uint8_t oled_asc2_1608[95][16];
extern uint8_t Monitor_Ram[8][128];
extern Keyboard_TypeDef     Keyboard_Struct;
Monitor_CTR_TypeDef         Monitor_Sruct;

//void Monitor_Write()
//{
//    static uint8_t col = 0;
//    static uint8_t row = 0;
//    if(Keyboard_Struct.Key_Ram[0])
//    {
//        uint8_t ascii_index = Keyboard_Struct.Key_Ram[1] - ' ';
//        for(uint8_t i=0;i<2;i++)
//        {
//            for(uint8_t j=0;j<8;j++)
//            {
//                Monitor_Ram[row][col + j] = oled_asc2_1608[ascii_index][row*8 + col];
//                col ++;
//            }
//            if(row % 2)
//            {
//                if(col == 128)
//                {
//                    col = 0;
//                    row ++;
//                }
//                else
//                {
//                    col -= 8;
//                    row --;
//                }
//            }
//            else
//            {
//                row ++;
//                col -= 8;
//            }
//        }
//    }
//}


void Monitor_Print()
{
    static uint8_t x;
    static uint8_t y;
    if(Keyboard_Struct.Key_Ram[0])
    {
        if(Keyboard_Struct.Key_Ram[1] == '\b')
        {
            if(x == 0 && y != 0)
            {
                y --;
                x = 15;
                OLED_WriteChar(&x, &y, ' ');
                y --;
                x = 15;
            }
            else if(x == 0 && y == 0)
            {
            }
            else
            {
                x --;
                OLED_WriteChar(&x, &y, ' ');
                x --;
            }
        }
        else
        {
            OLED_WriteChar(&x, &y, Keyboard_Struct.Key_Ram[1]);
        }
        Keyboard_Struct.Key_Ram[0] = 0;
    }
}
#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "main.h"

#define KEY_UP  (uint8_t)(1U << 0)
#define KEY_0   (uint8_t)(1U << 1)
#define KEY_1   (uint8_t)(1U << 2)
#define KEY_2   (uint8_t)(1U << 3)

void key_init(void);
uint8_t key_scan_blocking(void);

#endif

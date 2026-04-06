#include "Key_Led.h"

/**
 * @brief 按键获取（未消抖）
 * 
 * @return uint8_t 
 */
uint8_t Key_Read(void)
{
    uint8_t temp = 0;
    if (!DL_GPIO_readPins(KEY_PORT, KEY_S2_PIN)) temp = 1;
    if (!DL_GPIO_readPins(KEY_PORT, KEY_K1_PIN)) temp = 2;
    if (!DL_GPIO_readPins(KEY_PORT, KEY_K2_PIN)) temp = 3;

    return temp;
}

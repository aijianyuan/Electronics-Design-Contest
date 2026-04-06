#ifndef __SysTick_h
#define __SysTick_h

#include "SysConfig.h"

void SysTick_Increasment(void);
uint32_t Sys_GetTick(void);
uint32_t SysGetTick(uint32_t *timestamp);
void Delay(uint32_t xms);

extern volatile uint32_t uwTick;

#endif

#ifndef __Interrupt_h
#define __Interrupt_h

#include "SysConfig.h"

extern uint8_t enable_group1_irq;
extern bool Flag_MPU6050_Ready; //MPU6050是否准备好

void Interrupt_Init(void);

#endif

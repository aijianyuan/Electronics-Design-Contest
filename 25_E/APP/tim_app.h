#ifndef __TIM_APP_H__
#define __TIM_APP_H__

#include "bsp_system.h"
void pwm_set_duty(float duty);
void pwm_set_frqt(uint32_t freqt);
void pwm_task(void);
//void ic_proc(void);
#endif

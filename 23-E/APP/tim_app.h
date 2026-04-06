#ifndef __TIM_APP_H__
#define __TIM_APP_H__

#include "bsp_system.h"
void pwm_set_duty(float duty);
void pwm_set_freqt(uint32_t freqt);
void pwm_proc(void);
void ic_proc(void);
#endif

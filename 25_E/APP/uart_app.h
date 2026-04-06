#ifndef __UART_APP_H__
#define __UART_APP_H__

#include "bsp_system.h"

void uart_task(void);
void zero(void);
void set_send_rate(uint8_t rate);

//WheelPulses_t calculate_rotation_pulses(float angle_deg);
#endif

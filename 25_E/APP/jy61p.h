#ifndef __JY61P_H
#define __JY61P_H

#include "bsp_system.h"

void jy61p_ReceiveData(uint8_t RxData);
void Parse_JY61P_Buffer(uint8_t *buffer, uint16_t length);
extern float Roll,Pitch,Yaw;

#endif

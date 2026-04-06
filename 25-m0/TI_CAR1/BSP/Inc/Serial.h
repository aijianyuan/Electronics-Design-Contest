#ifndef __Serial_h
#define __Serial_h

#include "SysConfig.h"

#define MAX_RX_LENGTH 512
#define MAX_TX_LENGTH 512

void Serial_Init(void);
uint16_t MyPrintf(char *format, ...);
uint16_t MyPrintf_DMA(char *format, ...);

#endif

#include "adc_app.h"

uint32_t adc_dma_buf[2][30];
float adc_val[2];

void adc_task(void)
{
	adc_val[0]=adc_val[1]=0;
	
	for(uint8_t i=0;i<30;i++)
	{
		adc_val[0]+=adc_dma_buf[0][i];
		adc_val[1]+=adc_dma_buf[1][i];
	}
	
	adc_val[0]=adc_val[0]/30*3.3f/4096;//PA1
	adc_val[1]=adc_val[1]/30*3.3f/4096;//PA2
	
//	uart_printf(&huart1,"%.2f,%.2f\r\n",adc_val[0],adc_val[1]);
}
	


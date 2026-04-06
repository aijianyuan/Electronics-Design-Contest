#include "led_app.h"

uint8_t ucLed[2]={0,0}; 


void led_disp(uint8_t *ucLed)
{
    

	if(ucLed[0]==0)
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_9,GPIO_PIN_SET);
	}
	else 
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_9,GPIO_PIN_RESET);
	}
	if(ucLed[1]==0)
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_10,GPIO_PIN_SET);
	}
	else 
	{
		HAL_GPIO_WritePin(GPIOF,GPIO_PIN_10,GPIO_PIN_RESET);
	}
		
		
}

void led_task(void)
{
    led_disp(ucLed);

}

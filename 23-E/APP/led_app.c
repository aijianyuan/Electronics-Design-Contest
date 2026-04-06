#include "led_app.h"

uint8_t ucLed[8]={0,0,0,0,0,0,0,0}; 


void led_disp(uint8_t *ucLed)
{
    
    uint8_t temp = 0x00;
    
    static uint8_t temp_old = 0xff;

    for (int i = 0; i < 8; i++)
       
        temp |= (ucLed[i] << i);

    
    if (temp != temp_old)
    {
        
        GPIOC->ODR &= 0x00ff;       
        GPIOC->ODR |= ~(temp << 8); 
        GPIOD->BSRR |= 0x01 << 2;  
        GPIOD->BRR |= 0x01 << 2;   
        temp_old = temp;            
    }
}

uint8_t beef_state;
uint32_t beef_tick;


void led_proc(void)
{
	ucLed[0]=move_state;
	if(beef_state==1)
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
		if(HAL_GetTick()-beef_tick>1000)
		{
			beef_state=0;
		}
	}
	else
	{
		HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
	}
    led_disp(ucLed);

}

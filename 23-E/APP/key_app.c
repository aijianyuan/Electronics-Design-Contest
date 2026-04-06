#include "key_app.h"

uint8_t key_val = 0;  
uint8_t key_old = 0;  
uint8_t key_down = 0; 
uint8_t key_up = 0;   

uint8_t key_read(void)
{
  
  uint8_t temp = 0;  
  if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET)
    temp = 1;   
  if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET)
    temp = 2;  
  if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == GPIO_PIN_RESET)
    temp = 3; 
  if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
    temp = 4; 

  return temp;
}

uint32_t move_step=100;

uint8_t get_point_flag,run_mode;//获取坐标点标志位 运行模式

uint8_t reset_flag;

uint8_t green_start_flag;
uint8_t g_flag;

uint32_t key_1000ms;
uint8_t stop_flag;
void key_proc(void)
{
 
  key_val = key_read(); 
  key_down = key_val & (key_old ^ key_val);  
  key_up = ~key_val & (key_old ^ key_val);  
  key_old = key_val;


	if(key_down==1)
	{
//		if(run_mode==0)
//		{
			
//		}
//		get_point_flag=1;
		step_G[1]=step_G[0]=2;

		if(step_G[1]>0)//串口发送不可以删除，不然就不动 然后就是加点小延时 不然会给我指令吞掉
		{
//			uart_printf(&huart1,"gy=%.2f\r\n",(step_G[1]));
			Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_FRONT, GREEN_SPEED, START_NOW, (uint32_t)(3200), 0, 0);
		}
		else
		{
//			uart_printf(&huart1,"gy=%.2f\r\n",(step_G[1]));
			Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_BACK, GREEN_SPEED, START_NOW,(uint32_t)(3200), 0, 0);
		}
		HAL_Delay(3);
		if(step_G[0]>0)
		{
			
			Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_RIGHT, GREEN_SPEED, START_NOW, (uint32_t)(3200), 0, 0);
//			uart_printf(&huart1,"gdx=%.2f\r\n",(step_G[0]));
		}
		else
		{

//			uart_printf(&huart1,"gdx=%.2f\r\n",(step_G[0]));
			Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_LEFT, GREEN_SPEED, START_NOW,(uint32_t)(3200), 0, 0);
		}
		
		
//		Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_FRONT, GREEN_SPEED, START_NOW, (uint32_t)(3200), 0, 0);
		
	}
	else if(key_down==2)
	{		
		if(reset_flag==0)
		{
			Last_center_position[0]=center_position[0];
			Last_center_position[1]=center_position[1];
			init_big_rect();
			center_position[0]=(int)(record_point[0][0]+record_point[1][0]+record_point[2][0]+record_point[3][0])/4.0f;
			center_position[1]=(int)(record_point[0][1]+record_point[1][1]+record_point[2][1]+record_point[3][1])/4.0f;
			reset_flag=1;
		}
		
	}
	else if(key_down==3)
	{
		if(move_state==1)//如果找到矩形
		{
			run_mode=3;//运行问题二
			
			//给定初始值
			current_point=0;
			center_position[0]=divide_rect[0][0];
			center_position[1]=divide_rect[0][1];
					
		}
		
	}
	else if(key_down==4)//如果找到矩形
	{
		key_1000ms=HAL_GetTick();
		
	}
	
	if(key_up==4)
	{
		if(HAL_GetTick()-key_1000ms>1000)//长按启动追踪
		{
			if(move_state==1)
			{
	//			if(run_mode==3)
	//			{
					green_start_flag^=1;
					
					//给定初始值
					green_center_position[0]=last_r_g[0];
					green_center_position[1]=last_r_g[1];
					g_flag=1;
	//			}
				
			}
		}
		else//短按暂停
		{
			stop_flag^=1;
		}

	}

//	if(key_down==1)
//	{	
////		uart_printf(&huart1,"dy=%d\r\n",(move_step));
//		Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_FRONT, GREEN_SPEED, START_NOW, (uint32_t)move_step, 0, 0);
//		
////		ucLed[0]^=1;
//	}
//	else if(key_down==2)
//	{
////		uart_printf(&huart1,"dy=%d\r\n",(move_step));
//		Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_BACK, GREEN_SPEED, START_NOW, (uint32_t)move_step, 0, 0);
////		ucLed[0]^=1;
//	}
//	else if(key_down==3)
//	{	
////		uart_printf(&huart1,"dx=%d\r\n",(move_step));
//		Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_LEFT, GREEN_SPEED, START_NOW, (uint32_t)move_step, 0, 0);
////		ucLed[0]^=1;
//	}
//	else if(key_down==4)
//	{
////		uart_printf(&huart1,"dx=%d\r\n",(move_step));
//		Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_RIGHT, GREEN_SPEED, START_NOW, (uint32_t)move_step, 0, 0);
////		ucLed[0]^=1;
//	}
	
	

}



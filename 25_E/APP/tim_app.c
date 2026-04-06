#include "tim_app.h"

float duty=0.5f;
uint32_t freq=20000;
uint8_t measure_tick;


void pwm_set_duty(float duty)
{
	if(duty<0)
	{
		duty=0;
	}
	else if(duty>1.0f)
	{
		duty=1;
	}
	TIM1->CCR1=(TIM1->ARR+1)*duty;
	TIM1->EGR = TIM_EGR_UG;
}

void pwm_set_frqt(uint32_t freqt)
{
	
	uint32_t prescaler=1;
	uint32_t arr_val;
	uint32_t clock=168000000;
	arr_val=clock/(prescaler*freqt)-1;
	float duty_old;
	while(arr_val>0xffff)
	{
		prescaler++;
		arr_val=clock/(prescaler*freqt)-1;
	}
	
	duty_old=(float)TIM1->CCR1/(float)(TIM1->ARR+1);
	TIM1->ARR=arr_val;
	__HAL_TIM_SET_PRESCALER(&htim1,prescaler-1);
	TIM1->CCR1=duty_old*(TIM1->ARR+1);
	TIM1->EGR = TIM_EGR_UG;
}

void pwm_task(void)
{
	pwm_set_frqt(freq);
	pwm_set_duty(duty);
}
extern Encoder left_encoder;
extern Encoder right_encoder;
uint32_t led_tick,led_tick2;
extern int output_left,output_right,angle_output,line_output;

extern unsigned char gray_into_ff_flag; // 入圈触发器
extern unsigned int into_timer1000ms;

extern unsigned char gray_out_ff_flag; // 出圈触发器
extern unsigned int out_timer1000ms;

extern unsigned char gray_ff_count; // 出圈和入圈计数器
extern uint8_t digital_bitmap,last_digital_bitmap;
// TIM2 中断服务函数（1ms 中断）
uint8_t xh_flag;

void updata_point(void)
{
	/* 入圈触发器 */
				if(Digtal == 0x00)
				{
					gray_into_ff_flag = 1;
					if(++out_timer1000ms >= 1000) out_timer1000ms = 1000;
				}
				else if(gray_into_ff_flag)
				{
					gray_into_ff_flag = 0;
					if(out_timer1000ms == 1000)
					{
						gray_ff_count++;
					}
					out_timer1000ms = 0;
				}
				
				/* 出圈触发器 */
				if(Digtal != 0x00)
				{
					gray_out_ff_flag = 1;
					if(++into_timer1000ms >= 1000) into_timer1000ms = 1000;
				}
				else if(gray_out_ff_flag)
				{
					gray_out_ff_flag = 0;
					if(into_timer1000ms == 1000)
					{
						gray_ff_count++;
						
					}		
					into_timer1000ms = 0;
				}
				
				if(gray_ff_count==4){gray_ff_count=0;xh_flag_init();}//循环
				
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if(htim->Instance != htim2.Instance) return;
	
	if(++measure_tick>=5)//每5ms执行一次
	{
		new_PID_Task();
//		Encoder_Task();
//		Gray_Task();
//		PID_Task();
//		Car_State_Update();
		measure_tick=0;
	}
	updata_point();
	if(++led_tick2>=300)
	{
		
		
//		uart_printf(&huart3,"left %d right %d\r\n",output_left,output_right);
//		uart_printf(&huart6,"left=%.2f right=%.2f\r\n",left_encoder.speed_cm_s,right_encoder.speed_cm_s);
//		uart_printf(&huart3, "Digtal %d-%d-%d-%d-%d-%d-%d-%d\r\n",(Digtal>>0)&0x01,(Digtal>>1)&0x01,(Digtal>>2)&0x01,(Digtal>>3)&0x01,(Digtal>>4)&0x01,(Digtal>>5)&0x01,(Digtal>>6)&0x01,(Digtal>>7)&0x01);
		ucLed[1]^=1;
		led_tick2=0;
	}
	
					 
	
}

//uint32_t tim_ic_buffer[64];
//uint32_t tim_ic_val = 0;
//uint32_t tim_ic_temp = 0;
//uint32_t tim_ic_temp2 = 0;
//uint32_t tim_ic_buffer2[64];

//uint32_t tim_ic_temp_text,tim_ic_temp2_text;

//float duty_get;

//void ic_proc(void)
//{
//    tim_ic_temp = 0;
//    tim_ic_temp2=0;
//    
//    for (int i = 0; i < 64; i++)
//    {
//		if(i<60)
//		{
//			tim_ic_temp += tim_ic_buffer[i];
//			tim_ic_temp2+=tim_ic_buffer2[i];
//		}        
//		else
//		{
//			tim_ic_temp_text += tim_ic_buffer[i];
//			tim_ic_temp2_text+=tim_ic_buffer2[i];
//		}		
//    }
//////	//新加  加上可以清零但是测量范围缩小很多

//	memset(tim_ic_buffer+60,0,4*sizeof(uint32_t));
//	memset(tim_ic_buffer2+60,0,4*sizeof(uint32_t));
//	
//    tim_ic_temp /= 60;
//	tim_ic_temp2/=60;//高电平所占的时间
//	
//	 tim_ic_temp_text /= 4;
//	tim_ic_temp2_text/=4;//高电平所占的时间
//		
//	if(tim_ic_temp_text!=0&&tim_ic_temp>30)
//	{
//		duty_get=(float)tim_ic_temp2/(float)tim_ic_temp;//占空比
//		tim_ic_val = (int)((float)(1000.0f * 1000.0f) / (float)tim_ic_temp);
//	}
//	else
//	{
//		duty_get=0;
//		tim_ic_val=0;
//	}	  
//	//PB4   R39
//	//PA15  R40
//}



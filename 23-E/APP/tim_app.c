#include "tim_app.h"

float duty_=0.1;
uint32_t arr_val;
uint32_t prescaler = 1;
uint32_t freq=100;

void pwm_set_duty(float duty)
{
	TIM3->CCR2=(TIM3->ARR+1)*duty;
	 TIM3->EGR = TIM_EGR_UG;
}

//void pwm_set_freqt(uint32_t freqt)
//{
//	uint32_t clk=80000000;
//	
//	arr_val=clk/(prescaler*freqt)-1;
//	float duty;
//	if(arr_val>65535)
//	{
//		prescaler=(65535+arr_val)/65535;
//		
//		arr_val=clk/(prescaler*freqt)-1;
//	}
//	
//	duty=(float)TIM3->CCR2/(TIM3->ARR+1);
//	
//	TIM3->ARR=arr_val;
//	
//	__HAL_TIM_SET_PRESCALER(&htim3,prescaler-1);
//	
//	TIM3->CCR2=(arr_val+1)*duty;
//	
//	// 更新寄存器 //新加
//    TIM3->EGR = TIM_EGR_UG;
//}

void pwm_set_freqt(uint32_t freqt) {
    uint32_t clk = 80000000;
 

    // 计算 prescaler 和 ARR
    arr_val = clk / (prescaler * freqt) - 1;
    if (arr_val > 65535) {
        prescaler = (clk / (freqt * 65536)) + 1;//新改
        arr_val = clk / (prescaler * freqt) - 1;
    }

    // 限制 prescaler 范围
    if (prescaler > 65536) prescaler = 65536;

    // 保存当前占空比（基于新ARR计算）
    float duty = (float)TIM3->CCR2 / (TIM3->ARR + 1);

    // 更新寄存器
    TIM3->ARR = arr_val;
    __HAL_TIM_SET_PRESCALER(&htim3, prescaler - 1);
    TIM3->CCR2 = (arr_val + 1) * duty;

    // 触发一次更新事件
    TIM3->EGR = TIM_EGR_UG;
}



uint32_t tim_ic_buffer[64];
uint32_t tim_ic_val = 0;
uint32_t tim_ic_temp = 0;
uint32_t tim_ic_temp2 = 0;
uint32_t tim_ic_buffer2[64];

uint32_t tim_ic_temp_text,tim_ic_temp2_text;

float duty_get;

void ic_proc(void)
{
    tim_ic_temp = 0;
    tim_ic_temp2=0;
    
    for (int i = 0; i < 64; i++)
    {
		if(i<60)
		{
			tim_ic_temp += tim_ic_buffer[i];
			tim_ic_temp2+=tim_ic_buffer2[i];
		}        
		else
		{
			tim_ic_temp_text += tim_ic_buffer[i];
			tim_ic_temp2_text+=tim_ic_buffer2[i];
		}		
    }
////	//新加  加上可以清零但是测量范围缩小很多

	memset(tim_ic_buffer+60,0,4*sizeof(uint32_t));
	memset(tim_ic_buffer2+60,0,4*sizeof(uint32_t));
	
    tim_ic_temp /= 60;
	tim_ic_temp2/=60;//高电平所占的时间
	
	 tim_ic_temp_text /= 4;
	tim_ic_temp2_text/=4;//高电平所占的时间
		
	if(tim_ic_temp_text!=0&&tim_ic_temp>30)
	{
		duty_get=(float)tim_ic_temp2/(float)tim_ic_temp;//占空比
		tim_ic_val = (int)((float)(1000.0f * 1000.0f) / (float)tim_ic_temp);
	}
	else
	{
		duty_get=0;
		tim_ic_val=0;
	}	  
	//PB4   R39
	//PA15  R40
}


void pwm_proc(void)
{
	pwm_set_freqt(freq);
	pwm_set_duty(duty_);
}

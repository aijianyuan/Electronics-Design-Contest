#include "pid_app.h"

extern Encoder left_encoder;
extern Encoder right_encoder;

extern MOTOR left_motor;
extern MOTOR right_motor;

extern float yaw; // 偏航角（角度环当前值）

extern float g_line_position_error; // 循迹误差值（循迹环当前值）

/* PID 控制器实例 */
PID_T pid_speed_left;  // 左轮速度环
PID_T pid_speed_right; // 右轮速度环

PID_T pid_angle;       // 前进角度环
PID_T pid_angle_back;  // 返回角度环

PID_T pid_line;        // 循迹环
extern float target_left,target_right;
/* PID 参数定义 */
PidParams_t pid_params_left = {
    .kp = 8.0f,        
    .ki = 5.0000f,      
    .kd = 0.00f,      
    .out_min = -999.0f,
    .out_max = 999.0f,
};
PidParams_t pid_params_right = {
    .kp = 8.0f,        
    .ki = 5.0000f,      
    .kd = 0.00f,      
    .out_min = -999.0f,
    .out_max = 999.0f,
};
//15

//PidParams_t pid_params_left = {
//    .kp = 15,         // 降低比例增益，避免过度响应
//    .ki = 2,         // 大幅减小积分增益，控制积分速度
//    .kd = 10,         // 增加微分作用，抑制波动
//    .out_min = -999.0f,
//    .out_max = 999.0f,
//};
//PidParams_t pid_params_right = {
//    .kp = 15,        
//    .ki = 2,      
//    .kd = 10,      
//    .out_min = -999.0f,
//    .out_max = 999.0f,
//};
//0.7
//PidParams_t pid_params_angle = {
//    .kp = 0.5f,        
//    .ki = 0.003f,      
//    .kd = 0.00f,      
//    .out_min = -999.0f,
//    .out_max = 999.0f,
//};
PidParams_t pid_params_angle = {
    .kp = 10,        
    .ki = 0,      
    .kd = 160,      
    .out_min = -999.0f,
    .out_max = 999.0f,
};


PidParams_t pid_params_angle_back = {
    .kp = 140.0f * 0.6f,        
    .ki = 0.05000f,      
    .kd = 100.00f,      
    .out_min = -999.0f,
    .out_max = 999.0f,
};
//3
PidParams_t pid_params_line = {
    .kp = 2.5,        
    .ki = 0.000f,      
    .kd = 0.7,      
    .out_min = -999.0f,
    .out_max = 999.0f,
};
//PidParams_t pid_params_line = {
//    .kp = 3.0f,         // 按ZN推荐比例增益
//    .ki = 0.3f,         // 10ms周期下的积分增益
//    .kd = 7.5f,         // 10ms周期下的微分增益
//    .out_min = -999.0f,
//    .out_max = 999.0f,
//};

void PID_Init(void)
{
  pid_init(&pid_speed_left,
           pid_params_left.kp, pid_params_left.ki, pid_params_left.kd,
           0.0f, pid_params_left.out_max);
  
  pid_init(&pid_speed_right,
           pid_params_right.kp, pid_params_right.ki, pid_params_right.kd,
           0.0f, pid_params_right.out_max);
  
  pid_init(&pid_angle,
           pid_params_angle.kp, pid_params_angle.ki, pid_params_angle.kd,
           0.0f, pid_params_angle.out_max);
  
  pid_init(&pid_line,
           pid_params_line.kp, pid_params_line.ki, pid_params_line.kd,
           0.0f, pid_params_line.out_max);
  
  pid_init(&pid_angle_back,
           pid_params_angle_back.kp, pid_params_angle_back.ki, pid_params_angle_back.kd,
           0.0f, pid_params_angle_back.out_max);
  
  pid_set_target(&pid_speed_left, target_left);
  pid_set_target(&pid_speed_right,target_right);
  pid_set_target(&pid_angle, 0);
//  pid_set_target(&pid_angle_back, 20);
//  pid_set_target(&pid_line, 20);

}

uint8_t pid_running = 0; // PID 控制使能开关

uint8_t pid_mode = 0; // 0只有速度环 1速度加循迹

int output_left = 0, output_right = 0, angle_output = 0, line_output = 0;
bool angle_mode = 0; // 0-前进，1-返回

extern unsigned char yaw_mode;
extern float target_angle_val;
extern WheelPulses_t wheelpulses;
extern unsigned char gray_ff_count;

//float line_base_speed=20.055f;
float line_base_speed=25;//35
float forword_base_speed=30;


uint8_t jz_flag,jz_finish_flag,jz_flag_2=1,jz_flag_3=1;
extern float target_yaw;

uint8_t small_flag;

//38.66
uint8_t zero_flag;

void turn_to_target_yaw(float turn_yaw)
{
	zero_flag=1;
	target_yaw=turn_yaw;//根据实际改
}

uint8_t forword_tick,forword_flag;
int8_t turn_mode;//0 都转 1只向左 -1只向右
uint8_t line_first_flag=1;
uint8_t line_count;//无视次数

void forword(void)
{
	pid_mode=0;//只要速度环
	target_left=target_right=10;
	forword_flag=1;
	forword_tick=0;
}

void stop(void)
{
	pid_mode=0;//停止
	Motor_Brake(&left_motor);
	Motor_Brake(&right_motor);
	target_left=target_right=0;
}
uint8_t jz_2_tick,jz_2_start;
uint8_t jz_3_tick,jz_3_start;
uint8_t line_flag_2=1;
float last_yaw;
extern uint8_t xh_flag;

void xh_flag_init(void)
{
	xh_flag=1;
	jz_flag_3=1;
	jz_3_tick=0;
	jz_3_start=0;
	line_first_flag=1;
	jz_flag_2=1;
	jz_2_start=0;
	jz_2_tick=0;
	line_flag_2=1;
}
void Car_State_Update(void)
{
	switch(gray_ff_count)
	{
		case 0://第一次矫正 
			if(xh_flag==0)//没进入循环时
			{
				if(jz_flag)//启动时给1
				{
					turn_to_target_yaw(35);
					jz_flag=0;
				}
				if(jz_finish_flag)//矫正完成后前进
				{
					forword();
					jz_finish_flag=0;
				}
			}
			else//进入循环
			{
				if(jz_flag_3)//初始就一
				{
					stop();
					jz_3_start=1;
					jz_flag_3=0;
				}
				if(jz_3_start==1)
				{
					if(++jz_3_tick>=50)//等待250ms稳定之后再转
					{
						turn_to_target_yaw(180-yaw+last_yaw+29.8f);
						last_yaw=180-yaw+last_yaw;//坐标偏移
						jz_3_start=0;
					}	
				}
				if(jz_finish_flag)//矫正完成
				{			
					forword();
					jz_finish_flag=0;
				}
			}
		break;
		case 1://第一次进入		
			if(line_first_flag)
			{
				pid_mode=1;//循线模式
				turn_mode=-1;//开启向右循线
				line_first_flag=0;
			}
		break;
		case 2://第一次出去
			if(jz_flag_2)//初始就一
			{
				stop();
				jz_2_start=1;
				jz_flag_2=0;
			}
			if(jz_2_start==1)
			{
				if(++jz_2_tick>=50)//等待250ms稳定之后再转
				{
					turn_to_target_yaw(-180-yaw+last_yaw-33.37f);
					last_yaw=-180-yaw+last_yaw;
					jz_2_start=0;
				}	
			}
			if(jz_finish_flag)//矫正完成
			{
				forword();
				jz_finish_flag=0;
			}
		break;
		case 3://第二次斜线进入
//			stop();
				if(line_flag_2)
				{
					pid_mode=1;//循线模式
					turn_mode=1;//开启向左循线
					line_flag_2=0;
				}

		break;

	}
	
	if(forword_flag==1)
	{
		if(++forword_tick>=20)//先10运行一段时间(5*20ms)，在设置成forword_base_speed速度
		{
			if(forword_base_speed>target_left)
			{
				target_left+=2;
				target_right+=2;
			}
			else
			{
				target_left=target_right=forword_base_speed;
			}

			forword_tick=0;
		}
		
		if(pid_mode!=0)//自动关闭
		{
			forword_flag=0;
			forword_tick=0;
		}
	}
	if(pid_mode!=1)//自动关闭
	{
		turn_mode=0;
		line_count=0;
	}
}


float base_angle_speed;

void angle_control(void)
{
	if(fabs((double)(target_yaw-yaw))>20)
	{
		base_angle_speed=10;
	}
	else if(fabs((double)(target_yaw-yaw))>10)
	{
		base_angle_speed=5;
	}
	else if(fabs((double)(target_yaw-yaw))>5)
	{
		base_angle_speed=3;
	}
	else
	{
		base_angle_speed=1;
	}
	
	if(fabs((double)(target_yaw-yaw))<1)
	{
		target_left=0;
		target_right=0;
		jz_finish_flag=1;
	}
	else
	{
		target_left=base_angle_speed*(((target_yaw-yaw)<0)?1:-1);
		target_right=-target_left;
		jz_finish_flag=0;
	}
}

void line_contol(void)
{
	// 使用位置式 PID 计算利用循迹环计算输出
	if(turn_mode==1)
	{
		if(g_line_position_error>=0)//需要向左转 无视
		{
			g_line_position_error=0;
		}
		else//当需要向右转 解除无视
		{
			if(++line_count>=2)
			{
				turn_mode=0;
				line_count=0;
			}
			
		}
	}
	else if(turn_mode==-1)
	{
		if(g_line_position_error<=0)//需要向右转 无视
		{
			g_line_position_error=0;
		}
		else//当需要向左转 解除无视
		{
			if(++line_count>=2)
			{
				turn_mode=0;
				line_count=0;
			}
		}
	}
	
	line_output = pid_calculate_positional(&pid_line, g_line_position_error);
	target_left = line_base_speed - line_output;
	target_right = line_base_speed + line_output;

}
void PID_Task(void)
{
//  if(pid_running == false) return;
//  
//		if(pid_mode==2)//角度换控制
//		{
//			angle_control();
//		}    
//		else if(pid_mode==1) // 循迹环控制
//    {
//      line_contol();
//    }
//		//速度环控制
//		pid_set_target(&pid_speed_left,target_left);
//		pid_set_target(&pid_speed_right,target_right);	

//    // 使用位置式 PID 计算利用速度环计算输出
//    output_left= pid_calculate_incremental(&pid_speed_left, left_encoder.speed_cm_s);
//    output_right=pid_calculate_incremental(&pid_speed_right, right_encoder.speed_cm_s);
// 
//    // 输出限幅
//    output_left = pid_constrain(output_left, pid_params_left.out_min, pid_params_left.out_max);
//    output_right = pid_constrain(output_right, pid_params_right.out_min, pid_params_right.out_max);
//    
//    // 设置电机速度
//		if(target_left==0)
//		{
//			Motor_Brake(&left_motor);
//			pid_reset(&pid_speed_left);
//		}
//		
//		if(target_right==0)
//		{
//			Motor_Brake(&right_motor);
//			pid_reset(&pid_speed_right);
//		}
//		
//		Motor_Set_Speed(&left_motor, output_left);
//		Motor_Set_Speed(&right_motor, output_right);
}

PidParams_t pid_params_track= {
    .kp = 0.0f,        
    .ki = 0.0000f,      
    .kd = 0.00f,      
    .out_min = -2000.0f,
    .out_max = 2000.0f,
};

PID_T pid_track;  

int target_distance,target_track_x,target_track_y;
int val_position_x,val_position_y;
int output_track;

int base_speed=100;
int speed_x,speed_y;
float sin_x,sin_y;

float distance;

void new_PID_Init(void)
{
  pid_init(&pid_track,
           pid_params_track.kp, pid_params_track.ki, pid_params_track.kd,
           0.0f, pid_params_track.out_max);
    
  pid_set_target(&pid_track, target_distance);

}

void new_PID_Task(void)
{
  if(pid_running == false) return;
  		
	pid_set_target(&pid_track,target_distance);

	//传入实际值算脉冲，就是走的距离
	distance=(float)sqrt(((float)target_track_x-(float)val_position_x)*((float)target_track_x-(float)val_position_x)+((float)target_track_y-(float)val_position_y)*((float)target_track_y-(float)val_position_y));
	output_track= pid_calculate_incremental(&pid_track, distance);

	// 输出限幅
	output_track = pid_constrain(output_track, pid_params_track.out_min, pid_params_track.out_max);
	
	//计算分速度
	sin_x=((float)target_track_x-(float)val_position_x)/distance;
	sin_y=((float)target_track_y-(float)val_position_y)/distance;

	speed_x=base_speed*sin_x;
	speed_y=base_speed*sin_y;
	
	//驱动电机 相对运动
	my_Emm_V5_Pos_Control(&huart1,speed_x,output_track*sin_x,false);
	my_Emm_V5_Pos_Control(&huart2,speed_y,output_track*sin_y,false);
}


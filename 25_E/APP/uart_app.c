#include "uart_app.h"

extern uint8_t uart_dma_buffer_uart[6][128];
uint8_t uart_flag;
extern uint8_t pid_running;
extern MOTOR left_motor;
extern MOTOR right_motor;
extern float yaw;
extern int output_left,output_right,angle_output,line_output;
/*定义发送数据的帧头*/
uint8_t frame1 = 0xFF;
uint8_t frame2 = 0xAA;
float target_angle_val;
extern PID_T pid_angle;       // 前进角度环
extern uint8_t pid_mode;
extern Encoder left_encoder;
extern Encoder right_encoder;
extern PID_T pid_speed_left;  // 左轮速度环
extern PID_T pid_speed_right; // 右轮速度环
extern PidParams_t pid_params_line;
WheelPulses_t wheelpulses;
extern uint8_t jz_flag;
extern unsigned char gray_ff_count;

extern uint8_t jz_finish_flag;
extern uint8_t small_flag;

extern unsigned char gray_ff_count;
uint8_t uart_tick;
float target_left,target_right;
float target_yaw;
extern float base_angle_speed;
extern uint8_t zero_flag;
extern PID_T pid_speed_left;  // 左轮速度环
extern PID_T pid_speed_right; // 右轮速度环
extern PidParams_t pid_params_left;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart->Instance==USART1)
	{
		uart_flag=1;
	}
	if(huart->Instance==USART2)
	{
		uart_flag=2;
	}
	if(huart->Instance==USART3)
	{
		uart_flag=3;
	}
	if(huart->Instance==USART6)
	{
		uart_flag=6;
	}
	
}

/*写指令函数*/
void vJY901S_Send_Command(uint8_t ADDR,uint8_t DATAL,uint8_t DATAH){
	HAL_UART_Transmit(&huart2,(uint8_t*)&frame1,1,100); 					//帧头1
	HAL_UART_Transmit(&huart2,(uint8_t*)&frame2,1,100);						//帧头2
	HAL_UART_Transmit(&huart2,(uint8_t*)&ADDR,1,100);							//寄存器地址
	HAL_UART_Transmit(&huart2,(uint8_t*)&DATAL,1,100);						//数据第低八位
	HAL_UART_Transmit(&huart2,(uint8_t*)&DATAH,1,100);						//数据高八位
}

void zero(void)
{
	vJY901S_Send_Command(KEY,0x88,0xB5);							//写数据之前要先解锁寄存器
	HAL_Delay(100);
	vJY901S_Send_Command(CALSW,0x08,0x00);						//角度参考：以传感器当前的实际位置，让xy轴的角度归零，做一个相对归零的操作
//	vJY901S_Send_Command(GYROCALITHR,0x01,0x00);			//陀螺仪自动校准
	vJY901S_Send_Command(CALSW,0x04,0x00);						//z轴置零
	HAL_Delay(100);																	
	vJY901S_Send_Command(SAVE,0x00,0x00);							//保存指令
	
}


void set_send_rate(uint8_t rate)//无效函数
{
	vJY901S_Send_Command(KEY,0x88,0xB5);							//写数据之前要先解锁寄存器
//	HAL_Delay(50);
	vJY901S_Send_Command(RRATE,0x0b,0x00);
//	HAL_Delay(50);	
	vJY901S_Send_Command(SAVE,0x00,0x00);							//保存指令
}
void Start_Command_Handler(void) {
  pid_running=true;
	jz_flag=1;
//jz_finish_flag=1;
}

void Stop_Command_Handler(void) {
  pid_running=false;
	Motor_Brake(&left_motor);
	Motor_Brake(&right_motor);
	pid_reset(&pid_speed_left);
	pid_reset(&pid_speed_right);
}

WheelPulses_t calculate_rotation_pulses__3(float angle_deg) {
    // 每度对应的轮子脉冲数（从经验值换算）
    const float pulses_per_degree = 648.0f / 90.0f;

    // 限制角度范围
    if (angle_deg > 180.0f) angle_deg = 180.0f;
    if (angle_deg < -180.0f) angle_deg = -180.0f;

    // 计算单个轮子所需的脉冲数
    float pulse_count = pulses_per_degree * angle_deg;
		
	if(small_flag)
	{
		pulse_count=0.7*pulse_count;
	}
    WheelPulses_t result;
    result.left_wheel_pulses  = (int32_t)roundf(-pulse_count);  // 左轮反方向
    result.right_wheel_pulses = (int32_t)roundf(pulse_count);   // 右轮正方向

    return result;
}
WheelPulses_t calculate_rotation_pulses(float angle_deg) {
	
		WheelPulses_t result;

			// 每度对应的轮子脉冲数（从经验值换算）
			const float pulses_per_degree = 561.662f/2;

			// 限制角度范围
			if (angle_deg > 180.0f) angle_deg = 180.0f;
			if (angle_deg < -180.0f) angle_deg = -180.0f;

			// 计算单个轮子所需的脉冲数
			float pulse_count = pulses_per_degree * angle_deg;

			
			result.left_wheel_pulses  = (int32_t)roundf(-pulse_count);  // 左轮反方向
			result.right_wheel_pulses = (int32_t)roundf(pulse_count);   // 右轮正方向

    return result;
}


//串口1用于步进电机x
//串口2用于步进电机y
//串口3用于数据调试


//void my_Emm_V5_En_Control(UART_HandleTypeDef *huart, bool state);

//void my_Emm_V5_Vel_Control(UART_HandleTypeDef *huart, int16_t vel);

//void my_Emm_V5_Pos_Control(UART_HandleTypeDef *huart, int16_t vel, uint32_t clk, bool raF);

//void my_Emm_V5_Stop_Now(UART_HandleTypeDef *huart);

int32_t  control_vel,control_clk;

void uart_task(void)
{

//	uart_printf(&huart3,"{left}%.1f,%.2f,%.1f,%.1f,%.1f\r\n",target_left,left_encoder.speed_cm_s,pid_params_left.kp,pid_params_left.ki,pid_params_left.kd);
	if(++uart_tick>=15)//打印数据
	{

		
		uart_tick=0;
	}

	
	if(uart_flag==0) return;
	
	if(uart_flag==1)//串口1用于步进电机x
	{
		
		memset(uart_dma_buffer_uart[0],0,sizeof(uart_dma_buffer_uart[0]));
	}
	else if(uart_flag==2)//串口2用于步进电机y
	{
		uart_printf(&huart2,"%s\r\n",uart_dma_buffer_uart[1]);
		memset(uart_dma_buffer_uart[1],0,sizeof(uart_dma_buffer_uart[1]));
	}
	else if(uart_flag==3)//串口3用于数据调试
	{
		if (strcmp((const char *)uart_dma_buffer_uart[2], "start") == 0) {
        Start_Command_Handler();
				uart_printf(&huart3,"start_set_ok\r\n");
        }
		else if (strcmp((const char *)uart_dma_buffer_uart[2], "stop") == 0) {
       Stop_Command_Handler();
			uart_printf(&huart3,"stop_set_ok\r\n");
        }//6 x 2 y
		else if (sscanf((const char *)uart_dma_buffer_uart[2], "x_vel:%d clk_%d", &control_vel,&control_clk) == 2) {
			my_Emm_V5_Pos_Control(&huart2,control_vel,control_clk,false);  //false为相对运动，true为绝对运动
			uart_printf(&huart3,"x_vel_clk__set_ok\r\n");
    }
		else if (sscanf((const char *)uart_dma_buffer_uart[2], "y_vel:%d clk_%d", &control_vel,&control_clk) == 2) {
			my_Emm_V5_Pos_Control(&huart2,control_vel,control_clk,false);  //false为相对运动，true为绝对运动
			uart_printf(&huart3,"y_vel_clk_set_ok\r\n");
    }
		else if (sscanf((const char *)uart_dma_buffer_uart[2], "x_vel:%d", &control_vel) == 1) {

			Emm_V5_Pos_Control(1,0,10,0,3200,false,false);
			Emm_V5_Pos_Control(1,0,10,0,3200,false,false);
			Emm_V5_Pos_Control(1,0,10,0,3200,false,false);
			
//			uart_printf(&huart2,"x_vel_set_ok\r\n",uart_dma_buffer_uart[2]);
			
//			my_Emm_V5_Vel_Control(&huart6,control_vel);
//			uart_printf(&huart3,"set_ok\r\n");
    }
		else if (sscanf((const char *)uart_dma_buffer_uart[2], "y_vel:%d", &control_vel) == 1) {
			my_Emm_V5_Vel_Control(&huart2,control_vel);  
			
			uart_printf(&huart3,"y_vel_set_ok\r\n");
    }
		uart_printf(&huart3,"%s\r\n",uart_dma_buffer_uart[2]);
		memset(uart_dma_buffer_uart[2],0,sizeof(uart_dma_buffer_uart[2]));
	}
	else if(uart_flag==6)//
	{
		
		
		uart_printf(&huart6,"%s\r\n",uart_dma_buffer_uart[5]);
		memset(uart_dma_buffer_uart[5],0,sizeof(uart_dma_buffer_uart[5]));

	}
	
	uart_flag=0;

}

			/**
  * @brief    位置模式
  * @param    addr：电机地址
  * @param    dir ：方向        ，0为CW，其余值为CCW
  * @param    vel ：速度(RPM)   ，范围0 - 5000RPM
  * @param    acc ：加速度      ，范围0 - 255，注意：0是直接启动
  * @param    clk ：脉冲数      ，范围0- (2^32 - 1)个
  * @param    raF ：相位/绝对标志，false为相对运动，true为绝对值运动
  * @param    snF ：多机同步标志 ，false为不启用，true为启用
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */

#include "uart_app.h"

uint8_t uart_flag;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if(huart->Instance==USART1)
	{
//		printf("uart_dma:%s\r\n",uart_dma_buffer);
		uart_flag=1;
		
	}
	else if(huart->Instance==USART2)
	{
		uart_flag=2;
	}
	else if(huart->Instance==USART3)
	{
		uart_flag=3;
	}
}

int o_position[4][2],i_position[4][2];
uint8_t rect_flag[2];
int g_position[2],r_position[2],last_r_position[2];

int	center_position[2];
int	green_center_position[2];
int	Last_center_position[2];

int last_r_g[2];

int	center_position__[2];
int rect_pos[4][2];
	
float dx,dy;
uint8_t move_state;

float start_step=1;
float start_step_G=6;
float r_stop_step=8;

float distanc;
float distanc_green;
uint8_t current_point;
float run_rect[4][2];
uint8_t pos_state[2];
float step[2];
float step_G[2];
uint32_t start_tick;
uint32_t start_tick_G;
float llast_r[2];
uint16_t center_val[2];

uint16_t record_point[4][2];
uint8_t record_index;

uint8_t MINE_STEP,MINE_STEP_G;


float divide_rect[36][2];
float divide_big_rect[20][2];

uint8_t sum_point[7];
uint8_t back_flag;
uint8_t count=0;

float back_distance;

void get_rect(void)
{
	for(uint8_t i=0;i<4;i++)
	{
		
		run_rect[i][0]=(o_position[i][0]+i_position[i][0])/2.0f;
		run_rect[i][1]=(o_position[i][1]+i_position[i][1])/2.0f;
		uart_printf(&huart1,"%.2f,%.2f\r\n",run_rect[i][0],run_rect[i][1]);
	}
	
}

/**
 * @brief 将矩形的四条边平均分成指定数量的点，包括顶点
 * @param rect 矩形的四个顶点坐标，格式为[4][2]的浮点数组
 * @param segments 每条边要分成的段数（不包括顶点）
 * @param points 输出的点坐标数组，大小应为 ((segments+1)*4)[2]
 * @return 生成的点的总数
 */
int subdivide_Rect(float rect[4][2], int segments, float points[][2]) {
    int pointCount = 0;
    
    // 处理四条边
    for (int edge = 0; edge < 4; edge++) {
        int startIdx = edge;
        int endIdx = (edge + 1) % 4;  // 循环到第一个点
        
        float startX = rect[startIdx][0];
        float startY = rect[startIdx][1];
        float endX = rect[endIdx][0];
        float endY = rect[endIdx][1];
        
        // 计算每段的步长
        float stepX = (endX - startX) / (segments + 1);
        float stepY = (endY - startY) / (segments + 1);
        
        // 添加起始顶点
        points[pointCount][0] = startX;
        points[pointCount][1] = startY;
        pointCount++;
        
        // 分割当前边（不包括两端点）
        for (int i = 1; i <= segments; i++) {
            points[pointCount][0] = startX + stepX * i;
            points[pointCount][1] = startY + stepY * i;
            pointCount++;
        }
    }
    
    return pointCount;
}

/**
 * @brief 将矩形的四条边平均分成指定数量的点，包括端点
 * @param rect 矩形的四个顶点坐标，格式为[4][2]的uint16_t数组
 * @param segments 每条边要分成的段数（不包括端点）
 * @param points 输出的点坐标数组，格式为float[N][2]
 * @return 生成的点的总数((segments+1)*4)[2]
 */
int subdivideRectangle(uint16_t rect[4][2], int segments, float points[][2]) {
    int pointCount = 0;
    
    // 处理四条边
    for (int edge = 0; edge < 4; edge++) {
        int startIdx = edge;
        int endIdx = (edge + 1) % 4;  // 循环到第一个点
        
        float startX = (float)rect[startIdx][0];
        float startY = (float)rect[startIdx][1];
        float endX = (float)rect[endIdx][0];
        float endY = (float)rect[endIdx][1];
        
        // 添加起始端点
        points[pointCount][0] = startX;
        points[pointCount][1] = startY;
        pointCount++;
        
        // 分割当前边（不包括两端点）
        for (int i = 1; i < segments; i++) {
            float t = (float)i / (float)segments;
            points[pointCount][0] = startX + (endX - startX) * t;
            points[pointCount][1] = startY + (endY - startY) * t;
            pointCount++;
        }
    }
    
    return pointCount;
}
// 0错误 1正确
uint8_t check_rect(void)
{

	for(uint8_t i=0;i<4;i++)
	{
		for(uint8_t j=0;j<2;j++)
		{
			if(i_position[i][j]==0)
			{
				return 0;
			}
			
			if(o_position[i][j]==0)
			{
				return 0;
			}
			
		}
	}
				
	return 1;
}

void init_big_rect(void)
{
	record_point[0][0]=101;record_point[0][1]=46;
	record_point[1][0]=272;record_point[1][1]=40;
	record_point[2][0]=285;record_point[2][1]=211;
	record_point[3][0]=109;record_point[3][1]=221;
}

void move_contol_g(void)
{
//	if(run_mode==3&&green_start_flag==1)//跟踪模式 控制绿色
//	{
	if(green_start_flag==1)//跟踪模式
	{
		if(fabs(step_G[0])<MINE_STEP_G)
		{
			if(step_G[0]>0)
			{
				step_G[0]=MINE_STEP_G;
			}
			else
			{
				step_G[0]=-MINE_STEP_G;
			}
			
		}
		if(fabs(step_G[1])<MINE_STEP_G)
		{
			if(step_G[1]>0)
			{
				step_G[1]=MINE_STEP_G;
			}
			else
			{
				step_G[1]=-MINE_STEP_G;
			}					
		}
		if(step_G[1]>0)//串口发送不可以删除，不然就不动 然后就是加点小延时 不然会给我指令吞掉
		{
//			uart_printf(&huart1,"gy=%.2f\r\n",(step_G[1]));
			Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_FRONT, GREEN_SPEED, START_NOW, (uint32_t)(step_G[1]), 0, 0);
		}
		else
		{
//			uart_printf(&huart1,"gy=%.2f\r\n",(step_G[1]));
			Emm_V5_Pos_Control(GREEN_Y_ID, DIRECT_BACK, GREEN_SPEED, START_NOW,(uint32_t)(-step_G[1]), 0, 0);
		}
		HAL_Delay(3);
		if(step_G[0]>0)
		{
			
			Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_RIGHT, GREEN_SPEED, START_NOW, (uint32_t)(step_G[0]), 0, 0);
//			uart_printf(&huart1,"gdx=%.2f\r\n",(step_G[0]));
		}
		else
		{

//			uart_printf(&huart1,"gdx=%.2f\r\n",(step_G[0]));
			Emm_V5_Pos_Control(GREEN_X_ID, DIRECT_LEFT, GREEN_SPEED, START_NOW,(uint32_t)(-step_G[0]), 0, 0);
		}
			
//		HAL_Delay(3);
		
		
//		Emm_V5_Synchronous_motion(0);
	}	
}
//根据计算的step步进

void move_contol(void)
{
	
	
	if(fabs(step[0])<MINE_STEP)
	{
		if(step[0]>0)
		{
			step[0]=MINE_STEP;
		}
		else
		{
			step[0]=-MINE_STEP;
		}
		
	}
	if(fabs(step[1])<MINE_STEP)
	{
		if(step[1]>0)
		{
			step[1]=MINE_STEP;
		}
		else
		{
			step[1]=-MINE_STEP;
		}					
	}
	
	if(step[0]>0)//串口发送不可以删除，不然就不动 又要加延时
	{
		
		Emm_V5_Pos_Control(RED_X_ID, DIRECT_RIGHT, RED_SPEED, START_NOW, (uint32_t)(step[0]), 0, 0);
//		uart_printf(&huart1,"rdx=%.2f\r\n",(step[0]));
	}
	else
	{

//		uart_printf(&huart1,"rdx=%.2f\r\n",(step[0]));
		Emm_V5_Pos_Control(RED_X_ID, DIRECT_LEFT, RED_SPEED, START_NOW,(uint32_t)(-step[0]), 0, 0);
	}
	HAL_Delay(3);
	if(step[1]>0)
	{
//		uart_printf(&huart1,"ry=%.2f\r\n",(step[1]));
		Emm_V5_Pos_Control(RED_Y_ID, DIRECT_FRONT, RED_SPEED, START_NOW, (uint32_t)(step[1]), 0, 0);
	}
	else
	{

//		uart_printf(&huart1,"ry=%.2f\r\n",(step[1]));
		Emm_V5_Pos_Control(RED_Y_ID, DIRECT_BACK, RED_SPEED, START_NOW,(uint32_t)(-step[1]), 0, 0);
	}
//	HAL_Delay(3);

	
//	start_tick=HAL_GetTick();
}
void handel_data(void)
{
	if(uart_flag==1)
	{
//		uart_printf(&huart1,"Ruart1:%s\r\n",uart_dma_buffer_uart[0]);
		memset(uart_dma_buffer_uart[0],0,sizeof(uart_dma_buffer_uart[0]));
	}
	else if(uart_flag==2)
	{
//		if(sscanf((const char *)uart_dma_buffer_uart[1],"O:%d,%d;%d,%d;%d,%d;%d,%d",o_position[0],o_position[1],o_position[2],o_position[3]))
//		uart_printf(&huart1,"Ruart2:%s\r\n",uart_dma_buffer_uart[1]);
		memset(uart_dma_buffer_uart[1],0,sizeof(uart_dma_buffer_uart[1]));
	}
	else if(uart_flag==3)
	{
//		uart_printf(&huart1,"uart1:%s",uart_dma_buffer_uart[2]);
		if(move_state==0)
		{
			if(sscanf((const char *)uart_dma_buffer_uart[2],"I:%d,%d;%d,%d;%d,%d;%d,%d",&i_position[0][0],&i_position[0][1],&i_position[1][0],&i_position[1][1],&i_position[2][0],&i_position[2][1],&i_position[3][0],&i_position[3][1]))
			{
				
				
//					uart_printf(&huart1,"I:%d,%d;%d,%d;%d,%d;%d,%d\r\n",i_position[0][0],i_position[0][1],i_position[1][0],i_position[1][1],i_position[2][0],i_position[2][1],i_position[3][0],i_position[3][1]);
				uart_printf(&huart3,"OK_I");uart_printf(&huart1,"OK_I");
				rect_flag[1]=1;
			}
			if(sscanf((const char *)uart_dma_buffer_uart[2],"O:%d,%d;%d,%d;%d,%d;%d,%d",&o_position[0][0],&o_position[0][1],&o_position[1][0],&o_position[1][1],&o_position[2][0],&o_position[2][1],&o_position[3][0],&o_position[3][1]))
			{
				
				uart_printf(&huart3,"OK_O");uart_printf(&huart1,"OK_O");
////					uart_printf(&huart1,"O:%d,%d;%d,%d;%d,%d;%d,%d\r\n",o_position[0][0],o_position[0][1],o_position[1][0],o_position[1][1],o_position[2][0],o_position[2][1],o_position[3][0],o_position[3][1]);
				rect_flag[0]=1;
			}
				

		}
		
		if(rect_flag[0]&&rect_flag[1])//接收到矩形后
		{
			if(check_rect())
			{
				uart_printf(&huart3,"STOP_LASER");uart_printf(&huart1,"STOP_LASER");

				get_rect();
				sum_point[3]=subdivide_Rect(run_rect,8,divide_rect);
				rect_flag[0]=rect_flag[1]=0;
				move_state=1;
			}			
		}		
		
		if(sscanf((const char *)uart_dma_buffer_uart[2],"G:%d,%d!",&g_position[0],&g_position[1]))
		{
			
		//			center_position[0]=g_position[0];
		//			center_position[1]=g_position[1];
			ucLed[3]^=1;
			
			// 检查坐标变化是否超过30
			static int prev_g_position[2] = {0, 0};
			static uint8_t first_time = 1;
			int delta_x = (int)fabs((double)(g_position[0] - prev_g_position[0]));
			int delta_y = (int)fabs((double)(g_position[1] - prev_g_position[1]));
			// 更新前一次的位置
			prev_g_position[0] = g_position[0];
			prev_g_position[1] = g_position[1];
			
			if(first_time) {
				first_time = 0;
			} else if(delta_x > 30 || delta_y > 30) {
				// 坐标变化超过30，清空DMA并返回
				memset(uart_dma_buffer_uart[2], 0, sizeof(uart_dma_buffer_uart[2]));
				return;
			}
			
		//			if(run_mode==3&&green_start_flag==1)//跟踪模式
		//			{
			if(green_start_flag==1)//跟踪模式
			{
				//代表绿色检测到了刷新时间
				start_tick_G=HAL_GetTick();
				//计算绿与目标点的距离			
				distanc_green=(green_center_position[0]-g_position[0])*(green_center_position[0]-g_position[0])+(green_center_position[1]-g_position[1])*(green_center_position[1]-g_position[1]);
				distanc_green=sqrt(distanc_green);
				
				if(back_flag)//后退的速度
				{
					PID_X_G.Location_Kp=PID_Y_G.Location_Kp=1.0f;
					PID_X_G.Location_Ki=PID_Y_G.Location_Ki=0;
					MINE_STEP_G=2;
				}
				else//跟踪的速度
				{
					PID_X_G.Location_Kp=PID_Y_G.Location_Kp=2.0f;
					PID_X_G.Location_Ki=PID_Y_G.Location_Ki=0;
					MINE_STEP_G=2;
				}
				back_distance=(g_position[0]-r_position[0])*(g_position[0]-r_position[0])+(g_position[1]-r_position[1])*(g_position[1]-r_position[1]);
				back_distance=sqrt(back_distance);	

				static uint8_t first_flag=0;
				
				if(distanc_green>start_step_G||back_flag==1)//如果距离大于这个阈值就没有到达 start_step移动开始的步进
				{
					if(back_flag!=1)
					{
						PID_X_G.Location_Target_Val=green_center_position[0];
						PID_Y_G.Location_Target_Val=green_center_position[1];
						step_G[0]=LocationRing_PID_Realize(PID_X_G,g_position[0]);
						step_G[1]=LocationRing_PID_Realize(PID_Y_G,g_position[1]);							
						move_contol_g();
						
						
					}
					else if(back_distance<r_stop_step-0.5f)//后退模式 并且距离小于要求的距离才后退
					{
						PID_X_G.Location_Target_Val=green_center_position[0];
						PID_Y_G.Location_Target_Val=green_center_position[1];
						step_G[0]=LocationRing_PID_Realize(PID_X_G,g_position[0]);
						step_G[1]=LocationRing_PID_Realize(PID_Y_G,g_position[1]);							
						move_contol_g();
					}
					
														
				}
				else
				{
					if(first_flag<3)//
					{
						first_flag++;
						if(first_flag==2)//第2次追到目标点开始响
						{
							beef_state=1;
							beef_tick=HAL_GetTick();
						}
						
						ucLed[7]=1;
					}
					g_flag=0;//第一次给目标坐标标志位
				}
			}
		}

		
		if(sscanf((const char *)uart_dma_buffer_uart[2],"R:%d,%d?",&r_position[0],&r_position[1]))
		{
			
			
			// 检查是否不是第一次接收数据
			if(count > 0)
			{
				// 计算与上一次位置的差值
				int diff_x = (int)fabs((double)(r_position[0] - last_r_position[0]));
				int diff_y = (int)fabs((double)(r_position[1] - last_r_position[1]));
				
				// 如果差值大于30，认为本次数据无效，不处理该数据
				if(diff_x > 30 || diff_y > 30)
				{
				
					// 数据无效，不执行后续处理
					memset(uart_dma_buffer_uart[2], 0, sizeof(uart_dma_buffer_uart[2]));
					return;
				}
			}
			
			//代表检测到了红色 刷新绿色回退的时间  
			start_tick=HAL_GetTick();
		//			if(run_mode==0)//因为需要激光标定所以这里有处理
		//			{
			if(get_point_flag)//获取坐标点
			{
				record_point[record_index][0]=r_position[0];
				record_point[record_index][1]=r_position[1];
				get_point_flag=0;
				if(++record_index>=4){record_index=0;run_mode=1;current_point=0;}//采集完进入下一状态
				
				if(run_mode==1)//给定初始值
				{
					center_position[0]=record_point[0][0];
					center_position[1]=record_point[0][1];
				}
				
				//调试代码
				run_mode=1;current_point=0;
				init_big_rect();
								
				sum_point[1]=subdivideRectangle(record_point,4,divide_big_rect);
				center_position[0]=divide_big_rect[0][0];center_position[1]=divide_big_rect[0][1];
				
			}
		//			}
		//			if(run_mode==3&&green_start_flag==1)//跟踪模式
		//			{
			if(green_start_flag==1)//跟踪模式
			{
				if(g_flag!=1)
				{
					green_center_position[0]=r_position[0];
					green_center_position[1]=r_position[1];
				}
				
			}
			if(count==0)
			{
				last_r_position[0]=r_position[0];
				last_r_position[1]=r_position[1];
			}
			
			
			last_r_position[0]=r_position[0];
			last_r_position[1]=r_position[1];
			
			count++;
			ucLed[4]^=1;
			
			//计算红与目标点的距离			
			distanc=(center_position[0]-r_position[0])*(center_position[0]-r_position[0])+(center_position[1]-r_position[1])*(center_position[1]-r_position[1]);
			distanc=sqrt(distanc);	

			if(run_mode==1)
			{
				PID_X.Location_Kp=PID_Y.Location_Kp=0.7f;
				PID_X.Location_Ki=PID_Y.Location_Ki=0.7f;
				MINE_STEP=2;
			}
			else if(run_mode==3)
			{
				PID_X.Location_Kp=PID_Y.Location_Kp=2.0f;
				PID_X.Location_Ki=PID_Y.Location_Ki=0;
				MINE_STEP=2;
			}
			
						
			if(distanc>start_step)//如果距离大于这个阈值就没有到达 start_step移动开始的步进
			{

				if(green_start_flag==1)
				{
					distanc_green=(green_center_position[0]-g_position[0])*(green_center_position[0]-g_position[0])+(green_center_position[1]-g_position[1])*(green_center_position[1]-g_position[1]);
					distanc_green=sqrt(distanc_green);
					if(r_stop_step>distanc_green)//如果大于这个距离就不动
					{
						if(run_mode)//大于0是运行模式
						{
									
							PID_X.Location_Target_Val=center_position[0];
							PID_Y.Location_Target_Val=center_position[1];
							step[0]=LocationRing_PID_Realize(PID_X,r_position[0]);
							step[1]=LocationRing_PID_Realize(PID_Y,r_position[1]);	
							//调试绿光注释掉
							move_contol();
											
						}
					}
				}else if(run_mode)//大于0是运行模式
				{
							
					PID_X.Location_Target_Val=center_position[0];
					PID_Y.Location_Target_Val=center_position[1];
					step[0]=LocationRing_PID_Realize(PID_X,r_position[0]);
					step[1]=LocationRing_PID_Realize(PID_Y,r_position[1]);	
					//调试绿光注释掉
					move_contol();
									
				}
				
			}
			else//到达这个点之后更新目标点
			{
				if(reset_flag==0)//不是复位模式
				{
					if(++current_point>=sum_point[run_mode]){current_point=0;}
					//记录上上个点作为回退坐标
					llast_r[0]=last_r_g[0];
					llast_r[1]=last_r_g[1];
					
					//记录上一个红色坐标点作为第一个起始点
					last_r_g[0]=center_position[0];
					last_r_g[1]=center_position[1];
					
					if(run_mode==1)//根据模式重新赋值现在的目标点
					{
						center_position[0]=(int)divide_big_rect[current_point][0];
						center_position[1]=(int)divide_big_rect[current_point][1];
					}
					else if(run_mode==3)
					{
						center_position[0]=(int)divide_rect[current_point][0];
						center_position[1]=(int)divide_rect[current_point][1];
					}
					
					PID_X.Location_Integral=0;
					PID_Y.Location_Integral=0;
				}
				else
				{
					reset_flag=0;
					center_position[0]=Last_center_position[0];
					center_position[1]=Last_center_position[1];
				}
			}
		}
	
		memset(uart_dma_buffer_uart[2],0,sizeof(uart_dma_buffer_uart[2]));
	}
	
}

//void motor_back_g(void)
//{
//	
//		
//}



void uart_proc(void)
{

	if(HAL_GetTick()-start_tick>100)//调试完放到uart_proc的最前面
	{
//		move_contol();
//		start_tick=HAL_GetTick();
		back_flag=1;
		green_center_position[0]=llast_r[0];
		green_center_position[1]=llast_r[1];
		ucLed[1]^=1;
	}
	else
	{
		back_flag=0;
	}
	if(HAL_GetTick()-start_tick_G>100&&green_start_flag==1)
	{
		move_contol_g();//按照原来的计算的值再动一次
	}
	
	
	if(stop_flag) return;
	if(uart_flag==0) return;
	
	handel_data();
			
	uart_flag=0;
}


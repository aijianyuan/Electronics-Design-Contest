#ifndef BSP_SYSTEM_H
#define BSP_SYSTEM_H



#include "stdio.h"
#include "stdarg.h"
#include "string.h"
#include "math.h"
#include <stdint.h>
#include <stdint.h>
#include <stdbool.h>
//#include "rtc.h"
//#include "lcd.h"
#include "main.h"
#include "usart.h"
//#include "system.h"
//#include "filter.h"
#include "scheduler.h"
#include "led_app.h"
#include "key_app.h"
//#include "lcd_app.h"
#include "uart_app.h"
#include "adc_app.h"
//#include "i2c_hal.h"
//#include "rtc_app.h"
#include "tim_app.h"
#include "tim.h"
//#include "time.h"
#include "jy61p.h"
#include "i2c.h"
#include "hardware_iic.h"
#include "encoder_app.h"
#include "encoder_driver.h"
#include "motor_app.h"
#include "motor_driver.h"
#include "oled.h"
#include "pid.h"
#include "oled_driver.h"
#include "pid_app.h"
#include "Emm_V5.h"


typedef struct {
    int32_t left_wheel_pulses;
    int32_t right_wheel_pulses;
		int32_t left_start_count;
		int32_t right_start_count;
} WheelPulses_t;

extern uint8_t uart_dma_buffer_uart[6][128];
extern uint8_t ucLed[2];
extern uint32_t adc_dma_buf[2][30];
extern float adc_val[2];

//extern uint8_t uart_rx_dma_buffer[128];
//extern uint32_t dma_buff[2][30];
//extern float adc_value[2];
//extern RTC_TimeTypeDef time;
//extern RTC_DateTypeDef date;
//extern uint32_t tim_ic_buffer[64];
//extern uint32_t tim_ic_buffer2[64];
//extern uint32_t tim_ic_val;
//extern uint8_t first_run;

extern float duty;
extern uint32_t freq;

extern unsigned char Digtal;
extern unsigned char Anolog[8];
extern unsigned char rx_buff[256];
extern unsigned char Normal[8];
extern uint8_t pid_running;

//extern float duty_get;
#define SAVE 			0x00
#define CALSW 		0x01
#define RSW 			0x02
#define RRATE			0x03
#define BAUD 			0x04
#define AXOFFSET	0x05
#define AYOFFSET	0x06
#define AZOFFSET	0x07
#define GXOFFSET	0x08
#define GYOFFSET	0x09
#define GZOFFSET	0x0a
#define HXOFFSET	0x0b
#define HYOFFSET	0x0c
#define HZOFFSET	0x0d
#define D0MODE		0x0e
#define D1MODE		0x0f
#define D2MODE		0x10
#define D3MODE		0x11
#define D0PWMH		0x12
#define D1PWMH		0x13
#define D2PWMH		0x14
#define D3PWMH		0x15
#define D0PWMT		0x16
#define D1PWMT		0x17
#define D2PWMT		0x18
#define D3PWMT		0x19
#define IICADDR		0x1a
#define LEDOFF 		0x1b
#define GPSBAUD		0x1c

#define YYMM				0x30
#define DDHH				0x31
#define MMSS				0x32
#define MS					0x33
#define AX					0x34
#define AY					0x35
#define AZ					0x36
#define GX					0x37
#define GY					0x38
#define GZ					0x39
#define HX					0x3a
#define HY					0x3b
#define HZ					0x3c			
#define Roll_				0x3d
#define Pitch_				0x3e
#define Yaw_					0x3f
#define TEMP				0x40
#define D0Status		0x41
#define D1Status		0x42
#define D2Status		0x43
#define D3Status		0x44
#define PressureL		0x45
#define PressureH		0x46
#define HeightL			0x47
#define HeightH			0x48
#define LonL				0x49
#define LonH				0x4a
#define LatL				0x4b
#define LatH				0x4c
#define GPSHeight   0x4d
#define GPSYAW      0x4e
#define GPSVL				0x4f
#define GPSVH				0x50
#define q0          0x51
#define q1          0x52
#define q2          0x53
#define q3          0x54

#define KEY         0x69
#define GYROCALITHR 0x61
      
#define DIO_MODE_AIN 0
#define DIO_MODE_DIN 1
#define DIO_MODE_DOH 2
#define DIO_MODE_DOL 3
#define DIO_MODE_DOPWM 4
#define DIO_MODE_GPS 5		

#define HZ_10    0x06
#define HZ_20    0x07
#define HZ_50    0x08
#define HZ_100   0x09
#define HZ_200   0x0b

#define BIN1_Pin GPIO_PIN_8
#define BIN1_GPIO_Port GPIOE
#define BIN2_Pin GPIO_PIN_10
#define BIN2_GPIO_Port GPIOE
#define AIN1_Pin GPIO_PIN_12
#define AIN1_GPIO_Port GPIOE
#define AIN2_Pin GPIO_PIN_14
#define AIN2_GPIO_Port GPIOE

//typedef enum {
//    Idle = 0,
//    Busy = 1,
//    Wait = 2
//} DeviceState;
#endif

//数据类型	格式说明符	示例
//int	%d	printf("%d", 42);
//unsigned int	%u	printf("%u", 42);
//short	%hd	printf("%hd", 42);
//unsigned short	%hu	printf("%hu", 42);
//long	%ld	printf("%ld", 42L);
//unsigned long	%lu	printf("%lu", 42UL);
//long long	%lld	printf("%lld", 42LL);
//unsigned long long	%llu	printf("%llu", 42ULL);
//float	%f	printf("%f", 3.14f);
//double	%lf	printf("%lf", 3.14);
//char	%c	printf("%c", 'A');
//char[] (字符串)	%s	printf("%s", "Hello");
//void* (指针)	%p	printf("%p", &var);



//打印2进制数据可以判断位数的0或1更改char str[]字符串注意要加\0
//void eeprom_write_float(float value, uint8_t addr) {
//    uint8_t *byte_ptr = (uint8_t *)&value;  // 将 float 指针转换为 uint8_t 指针
//    eeprom_write(byte_ptr, addr, sizeof(float));  // 写入 4 个字节
//}
//float eeprom_read_float(uint8_t addr) {
//    uint8_t byte_array[sizeof(float)];  // 用于存储读取的字节数据
//    eeprom_read(byte_array, addr, sizeof(float));  // 读取 4 个字节



//    float value;
//    uint8_t *byte_ptr = (uint8_t *)&value;  // 将 float 指针转换为 uint8_t 指针
//    for (uint8_t i = 0; i < sizeof(float); i++) {
//        byte_ptr[i] = byte_array[i];  // 将字节数据复制到 float 的内存中
//    }
//    return value;
//}
// 如果要存16或32位的数据直接移位就行，如果是float就要用uint8_t*的指针来存



//默认正向
//    LCD_WriteReg(R1, 0x0000);   // set SS and SM bit		  //0x0100
//    LCD_WriteReg(R96, 0x2700);  // Gate Scan Line		  0xA700
//反向
//    LCD_WriteReg(R1, 0x0100);   // set SS and SM bit		  //0x0100
//    LCD_WriteReg(R96, 0xA700);  // Gate Scan Line		  0xA700
//		if(!strcmp("Y",((const char *)uart_dma_buffer)))
//		{
//			printf("Y:%d\r\n",para[1]);
//		}

// 内部时钟，捕获模式，  捕获引脚设置拉低 上面slave mode 和trigger source不选
//必须拉低
//	HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_2);
//	HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_3);
///TIM单通道采集PWM频率+占空比 
//volatile float TIM3CH2_Freq = 0.0;
//volatile float TIM3CH2_Duty = 0.0;
//volatile int capture_end_flag = 1;
// 
//volatile uint32_t high_val = 0;
//volatile uint32_t low_val = 0;

//volatile float TIM3CH2_Freq_PA2 = 0.0;
//volatile float TIM3CH2_Duty_PA2 = 0.0;
//volatile int capture_end_flag_PA2 = 1;
// 
//volatile uint32_t high_val_PA2 = 0;
//volatile uint32_t low_val_PA2 = 0;

//void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
//{    
//    static uint8_t capture_cnt = 1;    //电平捕捉计数
//    static uint8_t capture_cnt_PA2=1;
//    if(htim->Instance == TIM2)        //判断是否由定时器3产生
//    {
//        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)    //TIM3 通道2
//        {    
//            if(capture_end_flag == 0)
//            {
//                if(capture_cnt == 1)        //第一个上升沿
//                {
//                    capture_cnt = 2;
//                    __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_FALLING); //设置成下降沿触发
//                    __HAL_TIM_SetCounter(htim, 0);    //清空定时器计数值
//                    high_val = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);    //由第一个上升沿设为起始位置
//                    
//                }else if(capture_cnt == 2)    //第一个下降沿
//                {
//                    capture_cnt = 3;
//                    low_val = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);    //低电平起始位置
//                    __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2,TIM_INPUTCHANNELPOLARITY_RISING); //设置成上升沿触发
//                    
//                    
//                }else if(capture_cnt == 3)    //第二个上升沿
//                {
//                    capture_cnt = 1;
//                    high_val = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
//                      
//                    //计算频率
//                    TIM3CH2_Freq = (float)80000000 / 80 / (high_val+1);
//                    //计算占空比
//                    TIM3CH2_Duty = (float)(low_val+1) / (high_val+1);
//                    capture_end_flag = 1;
//                }
//            }
//        }
//		if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
//		{
//			if(capture_end_flag_PA2 == 0)
//            {
//                if(capture_cnt_PA2 == 1)        //第一个上升沿
//                {
//                    capture_cnt_PA2 = 2;
//                    __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_FALLING); //设置成下降沿触发
//                    __HAL_TIM_SetCounter(htim, 0);    //清空定时器计数值
//                    high_val_PA2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);    //由第一个上升沿设为起始位置
//                    
//                }else if(capture_cnt_PA2 == 2)    //第一个下降沿
//                {
//                    capture_cnt_PA2 = 3;
//                    low_val_PA2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);    //低电平起始位置
//                    __HAL_TIM_SET_CAPTUREPOLARITY(htim, TIM_CHANNEL_2,TIM_INPUTCHANNELPOLARITY_RISING); //设置成上升沿触发
//                    
//                    
//                }else if(capture_cnt_PA2 == 3)    //第二个上升沿
//                {
//                    capture_cnt_PA2 = 1;
//                    high_val_PA2 = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
//                      
//                    //计算频率
//                    TIM3CH2_Freq_PA2 = (float)80000000 / 80 / (high_val+1);
//                    //计算占空比
//                    TIM3CH2_Duty_PA2 = (float)(low_val+1) / (high_val+1);
//                    capture_end_flag_PA2 = 1;
//                }
//            }
//		}
//    }
//}
//只能这样打印
//void ic_proc(void)
//{

//	
//	if(capture_end_flag == 1)
//	{
//		
//		printf("PA1:%.2f\r\n", TIM3CH2_Freq);
//		printf("PA1:%.2f\r\n", TIM3CH2_Duty);
//		capture_end_flag = 0;
//	}
//		if(capture_end_flag_PA2 == 1)
//	{
//	
//		printf("PA2:%.2f\r\n", TIM3CH2_Freq_PA2);
//		printf("PA2:%.2f\r\n", TIM3CH2_Duty_PA2);
//		capture_end_flag_PA2 = 0;
//	}
//	
//}
//忽略某种字符
//    char input[] = "10 apples, 20 bananas";
//    int apples, bananas;

//    sscanf(input, "%d %*s %d %*s", &apples, &bananas);
//    printf("Apples: %d, Bananas: %d\n", apples, bananas);
//提取字符串
//    char input[] = "name:John,age:30";
//    char name[20];
//    int age;

//    sscanf(input, "name:%[^,],age:%d", name, &age);
//    printf("Name: %s, Age: %d\n", name, age);
//字符串转变数字
//atoi strtof
//第三个参数是个数*大小
//memset(data[data_count_last]+i,0,2*sizeof(uint16_t));
//math.h
//sqrt是开根号的用法
//fabs是取绝对值
//exp(x)      // e的x次幂
//log(x)      // 自然对数（ln）
//// 角度转弧度
//float deg2rad(float deg) {
//    return deg * (M_PI / 180.0f);
//}
//// 弧度转角度
//float rad2deg(float rad) {
//    return rad * (180.0f / M_PI);
//}
//void example_angle_conversion() {
//    float deg = 30.0f;
//    float rad = deg2rad(deg);
//    printf("30° = %.4f rad, sin(30°)=%.4f\n", rad, sinf(rad));
//}

//	提取字符串
//	token=strtok(str_data,",");//初次提取  提取是,号为止，不包括,
//	
//	while(token!=NULL)//继续提取
//	{
//		
//		
//		
//		data[data_count][data_index]=atoi(token) ;
//		
//		if(data[data_count][data_index]>999)
//		{
//			printf("error_61\r\n");
//			return 0;
//			
//		}
//		
//		data_index^=1;
//		
//		if(data_index==0) data_count++;

//		
//		token=strtok(NULL,",");
//	}

//void example_strstr_gps() {
//    char gps_data[] = "$GPGGA,114530,37.123,N,122.456,W,1,12,1.0,0.0,M,0.0,M,,*47";
//    char *gpgga = strstr(gps_data, "$GPGGA");//gpgga是指向找到的字符  第一个包含$GPGGA  字符为开始

//    if (gpgga != NULL) {
//        char *first_comma = strchr(gpgga, ',');//first_comma指向找到的字符  第一个包含,
//        if (first_comma != NULL) {
//            printf("GPS time: %.*s\n", 6, first_comma + 1); // 提取时间"114530" +1是跳过, 指定打印6个长度和.2f同理
//        }
//    } else {
//        printf("GPGGA field missing!\n");
//    }
//}

//%s	first_comma + 1	打印直到 \0（输出 "114530,37.123,N,..."）
//%.6s	first_comma + 1	固定打印 6 个字符（输出 "114530"）
//%.*s	6, first_comma + 1	动态指定长度（同 %.6s）

//struct tm tm1_buff={0};
//time_t time1;
//if(sscanf((const char *)uart_dma_buffer,"%4s:%4s:%4d%2d%2d%2d%2d",vehicle_kind_buf,vehicle_nam_buf,&tm1_buff.tm_year,&tm1_buff.tm_mon,&tm1_buff.tm_mday,&tm1_buff.tm_hour,&tm1_buff.tm_min)!=0)
//	{
//		
//		if(strcmp(vehicle_kind_buf,"CNBR")&&strcmp(vehicle_kind_buf,"VNBR"))
//		{
//			printf("kind:%s\r\n",vehicle_kind_buf);
//			printf("车辆种类不正确\r\n");
//			return 0;
//		}
//		
//		tm1_buff.tm_year-=1900;
//		tm1_buff.tm_mon-=1;
//		printf("%d  %d  %d  %d  %d\r\n",tm1_buff.tm_year,tm1_buff.tm_mon,tm1_buff.tm_mday,tm1_buff.tm_hour,tm1_buff.tm_min);
//		time1=mktime(&tm1_buff);
//		
//		
//		if(time1==(time_t)-1)
//		{
//			printf("解析失败\r\n");
//			return 0;
//		}
//	}

////void set_color_text(char *str,uint8_t pos,uint8_t length,uint8_t high_lightlength, uint16_t highlightColor,uint16_t defaulcolor,uint8_t line)
////{
////	int charWidth=16;
////	int lcd_Width=319;
////	
////	for(uint8_t i=0;i<length;i++)
////	{
////		int xpos=lcd_Width-(i*charWidth);

////		if(i<pos||i>pos+high_lightlength)
////		{
////			LCD_SetTextColor(defaulcolor);
////		}
////		else
////		{
////			LCD_SetTextColor(highlightColor);
////		}
////		LCD_DisplayChar(line,xpos,str[i]);
////	}
////}

////sprintf(timeString, "  Alarm:%02d:%02d:%02d    ",alarm_set.Hours,alarm_set.Minutes,alarm_set.Seconds);
////set_color_text(timeString, 8 + set_index * 3, strlen(timeString), 2-1, Red, White, Line4);


//排序函数
//int arr[] = {9, 3, 5, 5, 7};
//int size = sizeof(arr) / sizeof(arr[0]);


//int compare(const void *a, const void *b) {
//    return (*(int*)a - *(int*)b);
//}

//void stdlib_qsort(int arr[], int size) {
//    qsort(arr, size, sizeof(int), compare);
//}

//stdlib_qsort(arr, size);
//for (int i = 0; i < size; i++) {
//printf("%d ", arr[i]);
//}
//printf("\n");


//可以实现数字转字符串
// sprintf(str, "%d", number);

//if((int)(endstamp - startstamp) <= 0)
// {
//	 return -1;
// }

//单路ADC多通道采集
//2分频
//scan conversion mode 
//continuous conversion mode 
//number of conversion 
//sampking time 拉满
// HAL_ADCEx_Calibration_Start(&hadc2,ADC_SINGLE_ENDED);
//HAL_ADC_Start_DMA(&hadc2,(uint32_t*)&adc_dma_buf,90);
//void adc_proc(void)
//{
//	adc_val[0]=adc_val[1]=0;
//	
//	for(uint8_t i=0;i<30;i++)
//	{
//		adc_val[0]+=adc_dma_buf[i*3];
//		adc_val[1]+=adc_dma_buf[i*3+1];
//		adc_val[2]+=adc_dma_buf[i*3+2];
//	}
//	
//	adc_val[0]=adc_val[0]/30*3.3f/4096;
//	adc_val[1]=adc_val[1]/30*3.3f/4096;
//	adc_val[2]=adc_val[2]/30*3.3f/4096;
//	
//	printf("%.2f %.2f %.2f\r\n",adc_val[0],adc_val[1],adc_val[2]);
//}



//fabs里面要写double

//不足一小时是加3599计算
//lcd和printf会占用大量时间导致调度器不准所以要测量模块刷新时间
//pwm和捕获底层改好了
//长按逻辑可以用按键的转态机直接改temp=5不行
//报警次数直接在初始时就大于max_limit就不会计数所以不能
//清零又要考虑
//if(tim_ic_val<max_FH)
//	{
//		f_flag=1;
//	}
//	else if(f_flag==1)
//	{
//		f_flag=0;
//		FN_count++;
//	}所以可以把这一段放在初始测量前面

//频率测量范围的问题已经更新
//led闪烁不一定是按照设置的时间，所以每个设计时间的都要测试
//给不要用的模块删掉

//base的exponent次方
//pow(base, exponent);

//冒泡排序

//void bubble_sort(int arr[], int size) {
//    for (int i = 0; i < size - 1; i++) {          // 外层循环控制遍历轮数
//        bool swapped = false;                      // 优化：标记是否发生交换
//        for (int j = 0; j < size - 1 - i; j++) {  // 内层循环比较相邻元素
//            if (arr[j] > arr[j + 1]) {            // 如果前一个元素更大
//                // 交换相邻元素
//                int temp = arr[j];
//                arr[j] = arr[j + 1];
//                arr[j + 1] = temp;
//                swapped = true;                   // 标记发生交换
//            }
//        }
//        if (!swapped) break; // 本轮未交换说明数组已有序，提前退出
//    }
//}
//环形缓存区思想
//void add_data(void)
//{
//	get_frqt[0][start_index[0]].frqt=tim_ic_val2_ceil;
//	get_frqt[0][start_index[0]].tick=uwTick;
//	
//	start_index[0]++;
//	start_index[0]%=60;
//	
//	if(end_index[0]==start_index[0])
//	{
//		end_index[0]++;
//		end_index[0]%=60;
//	}
//	
//	while(uwTick-get_frqt[0][end_index[0]].tick>=3000)
//	{
//		end_index[0]++;
//		end_index[0]%=60;
//	}
//}
//遍历缓存区
//uint8_t i=start_index[1];
//while(i!=end_index[1])
//{

//	
//	i=(i+1)%60;
//}

//对环形缓冲区进行冒泡排序

//if (start_index >= end_index) {
//        size = start_index - end_index;
//    } else {
//        size = 40 - (end_index - start_index);
//    }

//void bubble_sort(record_data arr[]) {
//    

//    if (size <= 1) return;  // 不需要排序

//    // 将环形缓冲区数据复制到线性数组进行排序
//    float temp[size];
//    for (int i = 0; i < size; i++) {
//        temp[i] = arr[(end_index + i) % 40].record_v;
//    }

//    // 对线性数组进行排序
//    for (int i = 0; i < size - 1; i++) {
//        uint8_t swapped = 0;
//        for (int j = 0; j < size - 1 - i; j++) {
//            if (temp[j] > temp[j + 1]) {
//                float t = temp[j];
//                temp[j] = temp[j + 1];
//                temp[j + 1] = t;
//                swapped = 1;
//            }
//        }
//        if (!swapped) break;
//    }

//    // 将排序后的数据复制回环形缓冲区
//    for (int i = 0; i < size; i++) {
//        arr[(end_index + i) % 40].record_v=temp[i];
//    }
//}

//void printf_data(void)
//{
//				1			2			个数*大小
//	memcpy(&data_temp,&get_data,40*sizeof(record_data));   //是给2复制到一
//	bubble_sort(data_temp);
//	
//	uint8_t i=end_index;
//	while(i!=start_index)
//	{
//		printf("%.2f ",data_temp[i].record_v);
//		i=(i+1)%40;
//	}
//	
//	printf("\r\n");
//}

//一个定时器只有一个arr所以只有一个频率但是有不同的CCR所以频率只能一个但是占空比可以有多个

//定时器中断使用
//CUBEMX 随便使用定时器打开内部时钟就行了,配置PSC为8000-1, ARR为100-1就是10ms，自动重装载,配置定时器全局中断,加中断优先级
//KEIL   重写HAL_TIM_PeriodElapsedCallback函数 再开启中断HAL_TIM_Base_Start_IT(&htim4);

//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
////	 UNUSED(htim);
//	
//	if(htim == &htim4)
//	{

//	}		
//}


//to 612 链表使用
//typedef struct CoordinateNote
//{
//	uint16_t x;
//	uint16_t y;
//	struct CoordinateNote* next_node;
//}CoordinateNote;

//CoordinateNote * waypoint_head=NULL;

//uint8_t add_waypoint(uint16_t x,uint16_t y)//尾部插入节点
//{
//	CoordinateNote *curent=waypoint_head;
//		
//	while(curent!=NULL)//如果头节点不是空 轮训链表
//	{
//		if(curent->x==x&&curent->y==y)
//		{
//			printf("节点已存在\n");
//			return 0;
//		}
//		
//		if(curent->next_node==NULL)//如果下一个节点是空
//		{
//			break;
//		}
//		
//		curent=curent->next_node;
//	}
//	
//	CoordinateNote* new_note=(CoordinateNote *)malloc(sizeof(CoordinateNote));//申请空间
//	
//	if(new_note==NULL)
//	{
//		printf("申请不了空间\n");
//		return 0;
//	}
//	
//	new_note->x=x;
//	new_note->y=y;
//	new_note->next_node=NULL;
//	
//	if(curent==NULL)//如果是头节点为空就插入头节点
//	{
//		waypoint_head=new_note;
//	}
//	else//不然就就给他插入到尾部
//	{
//		curent->next_node=new_note;
//	}
//	
//	return 1;
//}

////uint8_t add_waypoint(uint16_t x,uint16_t y)//头部插入节点
////{
////	CoordinateNote * curent=waypoint_head;
////	
////	while(curent!=NULL)
////	{
////		
////		if(curent->x==x&&curent->y==y)
////		{
////			printf("已有节点");
////			return 0;
////		}
////		
////		if(curent->next_node==NULL)
////		{
////			break;
////		}
////		
////		curent=curent->next_node;
////		
////	}
////	
////	CoordinateNote *new_node=(CoordinateNote *)malloc(sizeof(CoordinateNote *));
////	
////	if(new_node==NULL)
////	{
////		printf("节点分配内存错误");
////	}
////	
////	new_node->x=x;
////	new_node->y=y;
////	
////	if(curent==NULL)//没有头指针就插入头节点
////	{
////		waypoint_head=new_node;
////	}
////	else//插入头部
////	{
////		new_node->next_node=waypoint_head;
////		waypoint_head=new_node;
////	}
////	return 1;
////}

//uint8_t remove_waypoint(uint16_t x,uint16_t y)
//{
//	CoordinateNote * curent=waypoint_head;
//	CoordinateNote * prev=NULL;
//	
//	while(curent!=NULL)//轮训
//	{
//		if(curent->x==x&&curent->y==y)
//		{
//			if(prev==NULL)//删除头指针
//			{
//				waypoint_head=curent->next_node;				
//			}
//			else
//			{
//				prev->next_node=curent->next_node;
//			}
//			
//			free(curent);
//			return 1;
//		}
//		prev=curent;
//		curent=curent->next_node;
//	}
//	return 0;
//}

//void print_waypoint(void)
//{
//	CoordinateNote * curent=waypoint_head;
//	
//	while(curent!=NULL)
//	{
//		printf("(%d,%d)\n",curent->x,curent->y);
//		curent=curent->next_node;
//	}
//}

//uint8_t get_num(char * data)
//{
//	    
//    uint8_t length = 0;
//    while (data[length] != '\0') {
//        length++;
//    }
//	
//	uint8_t num=0;
//	for(uint8_t i=0;i<length;i++)
//	{
//		if(data[i]==',')
//		{
//			num++;
//		}
//	}	
//	
//	return (num+1)/2;
//}	


//void handle_data(char * data)
//{
//	char * str=(char *)malloc(sizeof(char *)*sizeof(data)+1);//动态申请空间储存 有多少个就申请多少个
//	if(strcmp(str,"print")==0)
//	{
//		print_waypoint();
//	}
//	if(sscanf(data,"(%[^)])",str)==1)
//	{
//		printf("str=%s\n",str);
//		uint8_t num=get_num(str);
//		char * token=strtok(str,",");
//		if(token==NULL)
//		{
//			printf("token==NULL\n");
//		}
//		else
//		{
//			printf("token=%s\n",token);
//		}
//		
//		
//		printf("num=%d\n",num);
//		uint16_t* coordinate=(uint16_t*)malloc(sizeof(uint16_t*)*num);//动态申请空间储存 有多少个就申请多少个（数组）
//		uint8_t index=0;
//		if(coordinate==NULL)
//		{
//			printf("coordinate创建失败\n");
//		}
//		while(token!=NULL)
//		{
//			coordinate[index++]=atoi(token);
//			printf("token=%s\n",token);
//			token=strtok(NULL,",");
//		}
//		
//		if(index%2==0)
//		{
//			
//			for(uint8_t i=0;i<index/2;i++)
//			{
//				if(add_waypoint(coordinate[2*i],coordinate[2*i+1])==0)
//				{
//					printf("233_添加失败\n");
//					free(coordinate);//每次申请完之后就删除
//					free(str);//每次申请完之后就删除
//					return;
//				}
//				else
//				{
//					printf("add (%d,%d)\n",coordinate[2*i],coordinate[2*i+1]);
//				}
//			}
//			
//			free(coordinate);//每次申请完之后就删除
//			free(str);//每次申请完之后就删除
//			
//		}
//	}
//	else if(sscanf(data,"{%[^}]}",str)==1)
//	{
//		
//		
//		char * token=strtok(str,",");
//		
//		if(token==NULL)
//		{
//			printf("277——格式错误\n");
//		}
//		
//		uint8_t coordinate[2];
//		
//		coordinate[0]=atoi(token);
//		
//		token=strtok(NULL,",");
//		
//		coordinate[1]=atoi(token);
//		
//		remove_waypoint(coordinate[0],coordinate[1]);
//	}
//}



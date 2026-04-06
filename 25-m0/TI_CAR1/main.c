#include "SysConfig.h"

int main(void)
{// 系统初始化
    SYSCFG_DL_init();
    Task_Init();  // 项目原有任务初始化（包含电机、OLED、MPU6050等）
    while (1)
    {
        
        Task_Start(Sys_GetTick);
        
    }
}
#include "Grey_app.h"
#include "ti/iqmath/include/IQmathLib.h"

#define INDEX 0.2f //转向调试系数
#define DIS_INTERVAL _IQ(0.01f)// 假设相邻传感器间距为0.01米（1cm）
/* 函数功能：采集8个通道的模拟值并进行均值滤波
   参数说明：result - 存储8个通道处理结果的数组 */
void Get_Analog_value(unsigned short *result)
{
    unsigned char i,j;
    unsigned int Anolag=0;
    
    // 遍历8个传感器通道（3位地址线组合）
    for(i=0;i<8;i++)
    {
        // 通过地址线组合切换传感器通道（注意取反逻辑）
        Switch_Address_0(!(i&0x01));  // 地址线0，对应bit0
        Switch_Address_1(!(i&0x02));  // 地址线1，对应bit1
        Switch_Address_2(!(i&0x04));  // 地址线2，对应bit2

        // 每个通道采集8次ADC值进行均值滤波
        for(j=0;j<8;j++)
        {
            Anolag+=Get_adc_of_user();  // 累加ADC采样值
        }
				if(!Direction)result[i]=Anolag/8;  // 计算平均值
        else result[7-i]=Anolag/8;  // 计算平均值
        Anolag=0;  // 重置累加器
    }
}

/* 函数功能：将模拟值转换为数字信号（二值化处理）
   参数说明：
   adc_value - 原始ADC值数组
   Gray_white - 白色阈值数组
   Gray_black - 黑色阈值数组
   Digital - 输出的数字信号（按位表示） */
void convertAnalogToDigital(unsigned short *adc_value,unsigned short *Gray_white,unsigned short *Gray_black,unsigned char *Digital)
{
    for (int i = 0; i < 8; i++) {
        if (adc_value[i] > Gray_white[i]) {
            *Digital |= (1 << i);   // 超过白阈值置1（白色）
        } else if (adc_value[i] < Gray_black[i]) {
            *Digital &= ~(1 << i);  // 低于黑阈值置0（黑色）
        }
        // 中间灰度值保持原有状态
    }
}

/* 函数功能：归一化ADC值到指定范围
   参数说明：
   adc_value - 原始ADC值数组
   Normal_factor - 归一化系数数组
   Calibrated_black - 校准黑值数组
   result - 存储归一化结果的数组
   bits - ADC最大量程值（如255/1024等） */
void normalizeAnalogValues(unsigned short *adc_value,double *Normal_factor,unsigned short *Calibrated_black,unsigned short *result,double bits)
{
    for (int i = 0; i < 8; i++) {
        unsigned short n ;
        // 计算归一化值（减去黑电平后缩放）
        if(adc_value[i]<Calibrated_black[i]) n=0;  // 低于黑电平归零
        else n = (adc_value[i] - Calibrated_black[i]) * Normal_factor[i];

        // 限幅处理
        if (n > bits) {
            n = bits;
        }
        result[i]=n;
    }
}

/* 函数功能：传感器结构体初始化（首次初始化）
   参数说明：sensor - 传感器结构体指针 */
void No_MCU_Ganv_Sensor_Init_Frist(No_MCU_Sensor*sensor)
{
    // 清零所有校准数据和状态
    memset(sensor->Calibrated_black,0,16);
    memset(sensor->Calibrated_white,0,16);
    memset(sensor->Normal_value,0,16);
    memset(sensor->Analog_value,0,16);
    
    // 初始化归一化系数
    for(int i = 0; i < 8; i++)
    {
        sensor->Normal_factor[i]=0.0;
    }
    
    // 初始化状态变量
    sensor->Digtal=0;
    sensor->Time_out=0;
    sensor->Tick=0;
    sensor->ok=0;  // 标记未完成校准
}

/* 函数功能：传感器完整初始化（带校准参数）
   参数说明：
   sensor - 传感器结构体指针
   Calibrated_white - 校准白值数组
   Calibrated_black - 校准黑值数组 */
void No_MCU_Ganv_Sensor_Init(No_MCU_Sensor*sensor,unsigned short *Calibrated_white,unsigned short *Calibrated_black)
{
    No_MCU_Ganv_Sensor_Init_Frist(sensor);
    
    // 根据配置设置ADC量程
    if(Sensor_ADCbits==_8Bits)sensor->bits=255.0;
    else if(Sensor_ADCbits==_10Bits)sensor->bits=1024.0;
    else if(Sensor_ADCbits==_12Bits)sensor->bits=4096.0;
    else if(Sensor_ADCbits==_14Bits)sensor->bits=16384.0;

    // 设置采样超时时间（基础版/青春版）
    if(Sensor_Edition==Class)sensor->Time_out=1;
    else sensor->Time_out=10;

    double Normal_Diff[8];
    unsigned short temp;
    
    for (int i = 0; i < 8; i++)
    {
        // 确保白值 > 黑值（必要时交换）
        if(Calibrated_black[i]>=Calibrated_white[i])
        {
            temp=Calibrated_white[i];
            Calibrated_white[i]=Calibrated_black[i];
            Calibrated_black[i]=temp;
        }

        // 计算灰度阈值（1:2和2:1分界点）
        sensor->Gray_white[i]=(Calibrated_white[i]*2+Calibrated_black[i])/3;
        sensor->Gray_black[i]=(Calibrated_white[i]+Calibrated_black[i]*2)/3;

        // 保存校准数据
        sensor->Calibrated_black[i]=Calibrated_black[i];
        sensor->Calibrated_white[i]=Calibrated_white[i];

        // 处理无效校准数据（全黑/全白/相等情况）
        if ((Calibrated_white[i] == 0 && Calibrated_black[i] == 0)||
            (Calibrated_white[i]==Calibrated_black[i]))
        {
            sensor->Normal_factor[i] = 0.0;  // 无效通道
            continue;
        }
        
        // 计算归一化系数
        Normal_Diff[i] = (double)Calibrated_white[i] - (double)Calibrated_black[i];
        sensor->Normal_factor[i] = sensor->bits / Normal_Diff[i];
    }
    sensor->ok=1;  // 标记初始化完成
}

/* 函数功能：传感器主任务（无定时器版本）*/
void No_Mcu_Ganv_Sensor_Task_Without_tick(No_MCU_Sensor*sensor)
{
    Get_Analog_value(sensor->Analog_value);  // 采集数据
    convertAnalogToDigital(sensor->Analog_value, sensor->Gray_white,sensor->Gray_black,&sensor->Digtal);// 二值化处理
    normalizeAnalogValues(sensor->Analog_value,  sensor->Normal_factor,sensor->Calibrated_black,sensor->Normal_value,sensor->bits);// 归一化处理
}

/* 函数功能：传感器主任务（带定时器版本）*/
void No_Mcu_Ganv_Sensor_Task_With_tick(No_MCU_Sensor*sensor)
{
    if(sensor->Tick>=sensor->Time_out)  // 检查是否到达采样周期
    {
        // 执行数据采集和处理
        Get_Analog_value(sensor->Analog_value);
        convertAnalogToDigital(sensor->Analog_value,sensor->Gray_white,sensor->Gray_black,&sensor->Digtal);
        normalizeAnalogValues(sensor->Analog_value,sensor->Normal_factor,sensor->Calibrated_black,sensor->Normal_value,sensor->bits);  
        sensor->Tick=0;  // 重置定时器
    }
}

/* 函数功能：定时器tick递增 */
void Task_tick(No_MCU_Sensor*sensor)
{
    sensor->Tick++;
}

/* 函数功能：获取数字信号状态 */
unsigned char Get_Digtal_For_User(No_MCU_Sensor*sensor)
{
    return sensor->Digtal;  // 返回8位数字状态（每位对应一个传感器）
}

/* 函数功能：获取归一化后的数据
   返回值：1-成功 0-未初始化 */
unsigned char Get_Normalize_For_User(No_MCU_Sensor*sensor,unsigned short* result)
{
    if(!sensor->ok)return 0;
    else 
    {
        memcpy(result,sensor->Normal_value,16);  // 拷贝归一化数据
        return 1;     
    }
}

/* 函数功能：获取原始校准数据
   返回值：1-成功 0-未初始化 */
unsigned char Get_Anolog_Value(No_MCU_Sensor*sensor,unsigned short *result)
{   

    Get_Analog_value(sensor->Analog_value);  // 重新采集数据
    memcpy(result,sensor->Analog_value,16);
    if(!sensor->ok)return 0;
    else return 1;
}
// 1008-2147-1016-1577-1068-632-790-1268
//  3230-3269-3254-3213-3239-3146-3150-3239
No_MCU_Sensor sensor;
unsigned char Digtal;
unsigned short Anolog[8]={0};
unsigned short white[8]={2404, 3132, 2745, 2686, 2687, 2504, 2634, 2433};
unsigned short black[8]={2830,3069,2854,2813,2839,2746,2750,2839};
unsigned short Normal[8];

// int white[8] = {2723, 3391, 3099, 3021, 3065, 2867, 2970, 2699};
// int black[8] = {807, 1835, 973, 1011, 799, 688, 955, 1105};

void grey_init(void)
{
	//初始化传感器，不带黑白值
	No_MCU_Ganv_Sensor_Init_Frist(&sensor);
	No_Mcu_Ganv_Sensor_Task_Without_tick(&sensor);
    No_MCU_Ganv_Sensor_Init(&sensor,white,black);
}

void grey_task(void)
{
    //无时基传感器常规任务，包含模拟量，数字量，归一化量
    No_Mcu_Ganv_Sensor_Task_Without_tick(&sensor);
    // // 有时基传感器常规任务，包含模拟量，数字量，归一化量
    // No_Mcu_Ganv_Sensor_Task_With_tick(&sensor);
    //获取传感器数字量结果(只有当有黑白值传入进去了之后才会有这个值！！)
    Digtal=Get_Digtal_For_User(&sensor);

    // // my_printf(UART_0_INST,"Anolog %d-%d-%d-%d-%d-%d-%d-%d\r\n",Anolog[0],Anolog[1],Anolog[2],Anolog[3],Anolog[4],Anolog[5],Anolog[6],Anolog[7]);
    // //获取传感器模拟量结果(有黑白值初始化后返回1 没有返回 0)
    // if(Get_Anolog_Value(&sensor,Anolog)){
    // //  my_printf(UART_0_INST,"Anolog %d-%d-%d-%d-%d-%d-%d-%d\r\n",Anolog[0],Anolog[1],Anolog[2],Anolog[3],Anolog[4],Anolog[5],Anolog[6],Anolog[7]);
    // }

    // //获取传感器归一化结果(只有当有黑白值传入进去了之后才会有这个值！！有黑白值初始化后返回1 没有返回 0)
    // if(Get_Normalize_For_User(&sensor,Normal)){
    // // my_printf(UART_0_INST,"Normalize %d-%d-%d-%d-%d-%d-%d-%d\r\n",Normal[0],Normal[1],Normal[2],Normal[3],Normal[4],Normal[5],Normal[6],Normal[7]);

    // }
    //经典版理论性能1khz，只需要delay1ms，青春版100hz，需要delay10ms，否则不能正常使用
}

// 设置地址引脚的函数（根据地址编号设置三位地址引脚）
static void gray_set_address(uint8_t addr)
{
    My_GPIO_WritePin(Gray_Address_PORT, Gray_Address_PIN_0_PIN , (addr & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    My_GPIO_WritePin(Gray_Address_PORT, Gray_Address_PIN_1_PIN , (addr & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    My_GPIO_WritePin(Gray_Address_PORT, Gray_Address_PIN_2_PIN , (addr & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

// // // 采集八路灰度的主函数
// void my_gray_read(void)
// {
   
//     for (uint8_t i = 0; i < 8; ++i)
//     {
//         gray_set_address(i);                 // 设置地址选择当前通道
//         // 可选：延时确保地址稳定，如果硬件或MUX需要
//         // delay_us(10);  
//         delay_ms(2);           
//         Anolog[i] = adc_getValue();          // 获取ADC值

//         // 数字转换部分
//         if (Anolog[i] > white[i]) {
//             Normal[i] = 1;  // 高于白色阈值
//         } 
//         else if (Anolog[i] < black[i]) {
//             Normal[i] = 0;  // 低于黑色阈值
//         } 
//     }
    
// }

uint8_t address=0;
uint8_t digital_bitmap;
float g_line_position_error;

unsigned char gray_into_ff_flag; // 入圈触发器
unsigned int into_timer1000ms;

unsigned char gray_out_ff_flag; // 出圈触发器
unsigned int out_timer1000ms;

unsigned char gray_ff_count; // 出圈和入圈计数器

uint32_t sys_tick;

uint8_t delay_flag;
uint8_t run_delay_flag;
float old_run_distance;
uint8_t out_flag_count;
void run_delay(void)
{
    if(run_delay_flag)
    {
        if((run_distanse-old_run_distance)>=3)
        {
            Stop_Command_Handler();//启动急停延时1
            // gray_ff_count=0;

            //用于延时变量
            sys_tick=0;
            delay_flag=1; 
            run_delay_flag=0;
        }
    }
    
}
uint8_t out_flag;
void updata_point(void)
{
	/* 入圈触发器 */
    if(digital_bitmap == 0x00)
    {
        gray_into_ff_flag = 1;
        if(++out_timer1000ms >= 1000/16) out_timer1000ms = 1000/16;
    }
    else if(gray_into_ff_flag)
    {
        gray_into_ff_flag = 0;
        if(out_timer1000ms == 1000/16)
        {
            gray_ff_count++;

            
            // if(pid_mode==3&&g_line_position_error<0)//转向时候进入黑线
            // {
            //     jiasu_param_init();
            //     pid_mode=1;//开启循线
            // }
        }
        out_timer1000ms = 0;
    }
    
    /* 出圈触发器 */
    if(digital_bitmap != 0x00)
    {
        gray_out_ff_flag = 1;
        if(++into_timer1000ms >= 1000/16) into_timer1000ms = 1000/16;
    }
    else if(gray_out_ff_flag)
    {
        gray_out_ff_flag = 0;
        if(into_timer1000ms == 1000/16)
        {
            gray_ff_count++;
            
            //启动距离延时
            // run_delay_flag=1;
            // old_run_distance=run_distanse;       
        }		
        into_timer1000ms = 0;
    }

    
    			
}

uint8_t is_left_turn_flag;
uint8_t is_left_turn_detected(uint8_t bitmap)
{
    // 统计bitmap中有多少个黑线（0表示黑线）
    uint8_t black_count = 0;
    
    for (int i = 0; i < 8; i++) {
        if ((bitmap & (1 << i))) {  // 黑线表示为0
            black_count++;
        }
    }

    // 如果有3个及以上的传感器检测到黑线，判定为左转
    if (black_count >= 3) {
        return 1;
    }

    return 0;
}


// void my_gray_read(void)
// {
//     Anolog[address] = adc_getValue();     // 获取ADC值

//     if (Anolog[address] < black[address]) {
//         Normal[address] = 0;  // 低于黑色阈值
//     }
//     else {
//          Normal[address] = 1;  // 低于黑色阈值
//     } 

//     if(++address>=8) 
//     {
//         digital_bitmap = 0;  // 重要：每次处理前重置为0
//         // 将Normal数组转换为bitmap
//         // 由于Normal中0表示黑线，而原来的判断中1表示黑线，需要取反
//         for(uint8_t i=0; i<8; i++) {
//             if(Normal[i] == 0) {  // 如果检测到黑线
//                 digital_bitmap |= (1 << i);  // 设置对应位为1
//             }
//         }
        
//         // 使用 switch 判断偏差
//         switch (digital_bitmap)
//         {
//             case 0x18: g_line_position_error = 0;    break;
//             case 0x10: g_line_position_error = 0.75;  break;
//             case 0x08: g_line_position_error = -0.75; break;

//             case 0x0C: g_line_position_error = -1.5; break;
//             case 0x04: g_line_position_error = -2.5; break;
//             case 0x06: g_line_position_error = -3.5; break;
//             case 0x02: g_line_position_error = -4.5; break;
//             case 0x03: g_line_position_error = -5.5; break;
//             case 0x01: g_line_position_error = -6.5; break;

//             case 0x30: g_line_position_error = 1.5;  break;
//             case 0x20: g_line_position_error = 2.5;  break;
//             case 0x60: g_line_position_error = 3.5;  break;
//             case 0x40: g_line_position_error = 4.5;  break;
//             case 0xC0: g_line_position_error = 5.5;  break;
//             case 0x80: g_line_position_error = 6.5;  break;

//             default: g_line_position_error = 0; break;
//         }
//         address=0;


//         if (is_left_turn_detected(digital_bitmap)) {
//             is_left_turn_flag = 1;  // 设置左转标志
//         } else {
//             is_left_turn_flag = 0;
//         }
        
//         updata_point();
        

//     }
//     gray_set_address(address);                 // 设置地址选择当前通道       
// }

uint8_t check_left_turn_or_out(void)
{
    static uint16_t out_timer1000ms_local = 0;

    // 条件1：左转检测
    if (is_left_turn_detected(digital_bitmap)) {
        return 1;
    }

    // 条件2：出圈检测（digital_bitmap 全为0，保持一定时间）
    if (digital_bitmap == 0x00) {
        if (++out_timer1000ms_local >= (1000 / 16)) {
            out_timer1000ms_local = 1000 / 16;
            return 1;  // 判定为出圈
        }
    } else {
        out_timer1000ms_local = 0;
    }

    return 0;
}

uint8_t delay_lock;

void turn_set(void)
{
    target_yaw=-90+Yaw_old;
    // pid_running=true;
    pid_mode=3;//进入固定转角
    // delay_flag=0;
}

void delay_set(void)
{
    delay_flag=1;
    sys_tick=0;
    delay_lock=1;
}



//新加
void my_gray_read(void)
{
    Anolog[address] = adc_getValue();     // 获取ADC值

    if (Anolog[address] < black[address]) {
        Normal[address] = 0;  // 低于黑色阈值
    }
    else {
        Normal[address] = 1;
    } 

    if(++address >= 8) 
    {
        digital_bitmap = 0;
        for(uint8_t i = 0; i < 8; i++) {
            if(Normal[i] == 0) {
                digital_bitmap |= (1 << i);
            }
        }

        // 计算循迹误差
        switch (digital_bitmap)
        {
            case 0x18: g_line_position_error = 0; break;
            case 0x10: g_line_position_error = 1.5; break;
            case 0x08: g_line_position_error = -1.5; break;

            case 0x0C: g_line_position_error = -2.5; break;
            case 0x04: g_line_position_error = -3.5; break;
            case 0x06: g_line_position_error = -4.5; break;
            case 0x02: g_line_position_error = -6.5; break;
            case 0x03: g_line_position_error = -7.5; break;
            case 0x01: g_line_position_error = -8.5; break;
            case 0x30: g_line_position_error = 2.5; break;
            case 0x20: g_line_position_error = 3.5; break;
            case 0x60: g_line_position_error = 4.5; break;
            case 0x40: g_line_position_error = 5.5; break;
            case 0xC0: g_line_position_error = 6.5; break;
            case 0x80: g_line_position_error = 7.5; break;
            default: g_line_position_error = 0; break;
        }

        address = 0;

        if(pid_mode==1&&delay_lock!=1)
        {
            if(is_left_turn_detected(digital_bitmap))
            {
        
                is_left_turn_flag=1;    
                my_printf(UART_0_INST,"turn_flag\r\n");
            }
            else {
                is_left_turn_flag=0;
            }

            if(digital_bitmap==0)
            {
                out_flag_count++;
                
            }

            if(out_flag_count>=3)
            {
                out_flag=1;
                my_printf(UART_0_INST,"out_flag\r\n");
                out_flag_count=0;
            }
            else {
                out_flag=0;
            }
            
            if(out_flag)
            {

                delay_set();    
                // top_Command_Handler();
            }

        }
       
        
        // updata_point();
    }

    gray_set_address(address);       
}

//下面是错的
void my_new_gray_read(void)
{
    Anolog[address] = adc_getValue();     // 获取ADC值

    if (Anolog[address] < black[address]) {
        Normal[address] = 0;  // 低于黑色阈值
    }
    else {
        Normal[address] = 1;  // 高于黑色阈值
    } 

    if(++address >= 8) 
    {
        digital_bitmap = 0;
        int active_sensors = 0;
        float weighted_sum = 0;
        
        // 将Normal数组转换为bitmap并计算加权和
        for(uint8_t i=0; i<8; i++) {
            if(Normal[i] == 0) {  // 如果检测到黑线
                digital_bitmap |= (1 << i);  // 设置对应位为1
                weighted_sum += (i - 3.5);   // 传感器位置减去中心位置
                active_sensors++;
            }
        }
        
        // 使用加权平均计算偏差
        if(active_sensors > 0) {
            g_line_position_error = weighted_sum / active_sensors;
            
            // 对偏差进行平滑处理
            static float last_error = 0;
            g_line_position_error = 0.7 * g_line_position_error + 0.3 * last_error;
            last_error = g_line_position_error;
        } else {
            // 没有检测到黑线，保持上一次的偏差或使用特殊处理

            // 可以根据上一次的偏差方向决定
        }
        
        address = 0;
        updata_point();
    }
    
    gray_set_address(address);  // 设置地址选择当前通道
}


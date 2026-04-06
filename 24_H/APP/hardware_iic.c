#include "hardware_iic.h"

unsigned char Digtal;
unsigned char Anolog[8]={0};
unsigned char rx_buff[256]={0};
unsigned char Normal[8]={0};

unsigned char IIC_ReadByte(unsigned char Salve_Adress)
{
	unsigned char dat;
	HAL_I2C_Master_Receive(&hi2c1,Salve_Adress,&dat,1,1000);
	return dat;
}
unsigned char IIC_ReadBytes(unsigned char Salve_Adress,unsigned char Reg_Address,unsigned char *Result,unsigned char len)
{
	return HAL_I2C_Mem_Read(&hi2c1,Salve_Adress,Reg_Address,I2C_MEMADD_SIZE_8BIT,Result,len,1000)==HAL_OK;
}
unsigned char IIC_WriteByte(unsigned char Salve_Adress,unsigned char Reg_Address,unsigned char data)
{
	unsigned char dat[2]={Reg_Address,data};
	return HAL_I2C_Master_Transmit(&hi2c1,Salve_Adress,dat,2,1000)==HAL_OK;
}
unsigned char IIC_WriteBytes(unsigned char Salve_Adress,unsigned char Reg_Address,unsigned char *data,unsigned char len)
{
	return HAL_I2C_Mem_Write(&hi2c1,Salve_Adress,Reg_Address,I2C_MEMADD_SIZE_8BIT,data,len, 1000)==HAL_OK;
}
unsigned char Ping(void)
{
	unsigned char dat;
	IIC_ReadBytes(GW_GRAY_ADDR_DEF<<1,GW_GRAY_PING,&dat,1);
	if(dat==GW_GRAY_PING_OK)
	{
			return 0;
	}	
	else return 1;
}
unsigned char IIC_Get_Digtal(void)
{
	unsigned char dat;
	IIC_ReadBytes(GW_GRAY_ADDR_DEF<<1,GW_GRAY_DIGITAL_MODE,&dat,1);
	return dat;
}
unsigned char IIC_Get_Anolog(unsigned char * Result,unsigned char len)
{
	if(IIC_ReadBytes(GW_GRAY_ADDR_DEF<<1,GW_GRAY_ANALOG_BASE_,Result,len))return 1;
	else return 0;
}
unsigned char IIC_Get_Single_Anolog(unsigned char Channel)
{
	unsigned char dat;
	IIC_ReadBytes(GW_GRAY_ADDR_DEF<<1,GW_GRAY_ANALOG(Channel),&dat,1);
	return dat;
}
unsigned char IIC_Anolog_Normalize(uint8_t Normalize_channel)
{
	return IIC_WriteBytes(GW_GRAY_ADDR_DEF<<1,0xCF,&Normalize_channel,1);
}
unsigned short IIC_Get_Offset(void )
{
	unsigned char dat[2]={0};
	IIC_ReadBytes(GW_GRAY_ADDR_DEF<<1,Offset,dat,2);
	return (unsigned short)dat[0]|(unsigned short)dat[1]<<8;
}

void genwei_init(void)
{
	while(Ping())
	{
		HAL_Delay(100);
		uart_printf(&huart1,"Ping Faild Try Again!\r\n");
	}
	
	uart_printf(&huart1,"Ping Init_OK!\r\n");
}
int threshold[8] = {110, 200, 200, 130, 150, 130, 130, 130};
int Digital_result[8];
float g_line_position_error; // 循迹误差值

unsigned char gray_into_ff_flag; // 入圈触发器
unsigned int into_timer1000ms;

unsigned char gray_out_ff_flag; // 出圈触发器
unsigned int out_timer1000ms;

unsigned char gray_ff_count; // 出圈和入圈计数器

uint8_t digital_bitmap,last_digital_bitmap;
void IIC_task(void)//获取模拟量，自己调阈值
{
			
			
			//获取传感器模拟量结果
			if(IIC_Get_Anolog(Anolog,8)){
				// 比较模拟量与阈值并生成数字量
        for(int i = 0; i < 8; i++) {
            if(Anolog[i] > threshold[i]) {
                Digital_result[i] = 0;
            } else {
                Digital_result[i] = 1;
            }
        }
				
				// 将数字量数组转为位图
				last_digital_bitmap=digital_bitmap;
        digital_bitmap = 0;
        for (int i = 0; i < 8; i++) {
            digital_bitmap <<= 1;
            digital_bitmap |= Digital_result[i];
        }
				
				// 使用 switch 判断偏差
        switch (digital_bitmap)
        {
            case 0x18: g_line_position_error = 0;    break;
            case 0x10: g_line_position_error = 1.5;  break;
            case 0x08: g_line_position_error = -1.5; break;

            case 0x0C: g_line_position_error = -2.5; break;
            case 0x04: g_line_position_error = -3.5; break;
            case 0x06: g_line_position_error = -4.5; break;
            case 0x02: g_line_position_error = -5.5; break;
            case 0x03: g_line_position_error = -6.5; break;
            case 0x01: g_line_position_error = -7.5; break;

            case 0x30: g_line_position_error = 2.5;  break;
            case 0x20: g_line_position_error = 3.5;  break;
            case 0x60: g_line_position_error = 4.5;  break;
            case 0x40: g_line_position_error = 5.5;  break;
            case 0xC0: g_line_position_error = 6.5; break;
            case 0x80: g_line_position_error = 7.5; break;

            default: g_line_position_error = 0; break;
        }
				

				
//				uart_printf(&huart3, "Position error: %.1f\r\n", g_line_position_error);
				
//			// 打印数字量数组
//        uart_printf(&huart3, "Digital %d-%d-%d-%d-%d-%d-%d-%d\r\n",
//                    Digital_result[0], Digital_result[1], Digital_result[2], Digital_result[3],
//                    Digital_result[4], Digital_result[5], Digital_result[6], Digital_result[7]);

			}
				
}

//直接根据校准获取数字量，不要自己调，还更准
void Gray_Task(void)
{
    //获取传感器开关量结果
    Digtal=~IIC_Get_Digtal();
//    Uart_Printf(&huart1, "Digtal %d-%d-%d-%d-%d-%d-%d-%d\r\n",(Digtal>>0)&0x01,(Digtal>>1)&0x01,(Digtal>>2)&0x01,(Digtal>>3)&0x01,(Digtal>>4)&0x01,(Digtal>>5)&0x01,(Digtal>>6)&0x01,(Digtal>>7)&0x01);
    IIC_Anolog_Normalize(0x00);//为了下一次循环是非归一化，所以清零
  
    switch (Digtal)
    {
        // ------------------ 黑线在正中心或附近 ------------------
        case 0x18: g_line_position_error = 0;    break; // 传感器 3,4 (最理想状态)
        case 0x10: g_line_position_error = 2.5;  break; // 传感器 4 (轻微偏右)
        case 0x08: g_line_position_error = -2.5; break; // 传感器 3 (轻微偏左)

        // -------------------- 黑线在左侧 (需要向左转) --------------------
        case 0x0C: g_line_position_error = -3.5; break; // 传感器 2,3
        case 0x04: g_line_position_error = -4.5; break; // 传感器 2
        case 0x06: g_line_position_error = -5.5; break; // 传感器 1,2
        case 0x02: g_line_position_error = -6.5; break; // 传感器 1
        case 0x03: g_line_position_error = -7.5; break; // 传感器 0,1
        case 0x01: g_line_position_error = -8.5; break; // 传感器 0 (最左)

        // -------------------- 黑线在右侧 (需要向右转) --------------------
        case 0x30: g_line_position_error = 3.5;  break; // 传感器 4,5
        case 0x20: g_line_position_error = 4.5;  break; // 传感器 5
        case 0x60: g_line_position_error = 5.5;  break; // 传感器 5,6
        case 0x40: g_line_position_error = 6.5;  break; // 传感器 6
        case 0xC0: g_line_position_error = 7.5;  break; // 传感器 6,7
        case 0x80: g_line_position_error = 8.5;  break; // 传感器 7 (最右)
        
				
				// ------------------- 三个传感器同时激活 -------------------
				case 0x0E: g_line_position_error = -2.5; break; 
				case 0x1C: g_line_position_error = -1.5; break; 
				case 0x38: g_line_position_error = 1.5;  break; 
				case 0x07: g_line_position_error = -6.5; break; 
				case 0x70: g_line_position_error = 2.5;  break; 
				case 0xE0: g_line_position_error = 6.5;  break; 
        default:
            g_line_position_error = 0;
            break;
    }
}

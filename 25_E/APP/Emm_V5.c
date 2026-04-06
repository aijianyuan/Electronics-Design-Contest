#include "Emm_V5.h"

/**********************************************************
***	Emm_V5.0步进闭环控制例程
***	编写作者：ZHANGDATOU
***	技术支持：张大头闭环伺服
***	淘宝店铺：https://zhangdatou.taobao.com
***	CSDN博客：http s://blog.csdn.net/zhangdatou666
***	qq交流群：262438510
**********************************************************/

/**
  * @brief    将当前位置清零
  * @param    addr  ：电机地址
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
/**
  * @brief    使能信号控制（默认使能电机，电机地址默认0，多机同步标志默认不启用）
  * @param    huart  ：串口句柄
  * @param    state  ：使能状态，true 为使能电机，false 为关闭电机，默认 true
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void my_Emm_V5_En_Control(UART_HandleTypeDef *huart, bool state)
{
  uint8_t cmd[16] = {0};

  // 固定值
  uint8_t addr = 0;            // 默认电机地址
  bool snF = false;            // 默认不启用多机同步
  uint8_t enableState = (state) ? 0x01 : 0x00;  // 使能状态

  // 装载命令
  cmd[0]  = addr;             // 地址
  cmd[1]  = 0xF3;             // 功能码
  cmd[2]  = 0xAB;             // 辅助码
  cmd[3]  = enableState;      // 使能状态
  cmd[4]  = snF;              // 多机同步标志
  cmd[5]  = 0x6B;             // 校验字节

  // 发送命令
  uart_printf(huart, "%s", cmd);
}
/**
  * @brief    速度模式控制（使用默认地址0、不启用同步，速度符号决定方向）
  * @param    huart：串口句柄
  * @param    vel ：速度(RPM)，范围 -5000 ~ +5000，正数为CW，负数为CCW
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void my_Emm_V5_Vel_Control(UART_HandleTypeDef *huart, int16_t vel)
{
  uint8_t cmd[16] = {0};

  // 固定值
  uint8_t addr = 0;            // 默认电机地址
  bool snF = false;            // 默认不启用多机同步
  uint8_t acc = 0;             // 默认加速度为0（直接启动）
  uint8_t dir = (vel >= 0) ? 0x00 : 0x01;  // 根据速度符号决定方向
  uint16_t absVel = (uint16_t)(vel >= 0 ? vel : -vel);  // 取速度的绝对值

  // 装载命令
  cmd[0]  = addr;
  cmd[1]  = 0xF6;             // 功能码
  cmd[2]  = dir;              // 方向
  cmd[3]  = (uint8_t)(absVel >> 8);  // 速度(RPM) 高8位
  cmd[4]  = (uint8_t)(absVel >> 0);  // 速度(RPM) 低8位
  cmd[5]  = acc;              // 加速度
  cmd[6]  = snF;              // 多机同步标志
  cmd[7]  = 0x6B;             // 校验字节

  // 发送命令
  uart_printf(huart, "%s", cmd);
}
/**
  * @brief    位置模式控制（使用默认地址0、不启用同步，速度符号决定方向）
  * @param    huart：串口句柄
  * @param    vel ：速度(RPM)，范围 -5000 ~ +5000，正数为CW，负数为CCW
  * @param    clk ：脉冲数，范围 0 ~ (2^32 - 1)
  * @param    raF ：相对/绝对位置标志，false为相对运动，true为绝对运动
  */
void my_Emm_V5_Pos_Control(UART_HandleTypeDef *huart, int16_t vel, uint32_t clk, bool raF)
{
  uint8_t cmd[16] = {0};
  
  // 固定值
  uint8_t addr = 0;     // 默认电机地址
  bool snF = false;     // 默认不启用多机同步
  uint8_t acc = 0;      // 默认加速度为0（直接启动）
  uint8_t dir = (vel >= 0) ? 0x00 : 0x01;  // CW or CCW
  uint16_t absVel = (uint16_t)(vel >= 0 ? vel : -vel); // 取速度绝对值

  // 装载命令
  cmd[0]  = addr;
  cmd[1]  = 0xFD;
  cmd[2]  = dir;
  cmd[3]  = (uint8_t)(absVel >> 8);
  cmd[4]  = (uint8_t)(absVel >> 0);
  cmd[5]  = acc;
  cmd[6]  = (uint8_t)(clk >> 24);
  cmd[7]  = (uint8_t)(clk >> 16);
  cmd[8]  = (uint8_t)(clk >> 8);
  cmd[9]  = (uint8_t)(clk >> 0);
  cmd[10] = raF;
  cmd[11] = snF;
  cmd[12] = 0x6B;

  // 发送命令
  uart_printf(huart, "%s", cmd);
}

void my_Emm_V5_Stop_Now(UART_HandleTypeDef *huart)
{
  uint8_t cmd[16] = {0};
  
  // 设置默认值：电机地址为0，多机同步标志为false
  uint8_t addr = 0;      // 默认电机地址为0
  bool snF = false;      // 默认不启用多机同步
  
  // 装载命令
  cmd[0] = addr;         // 地址
  cmd[1] = 0xFE;         // 功能码
  cmd[2] = 0x98;         // 辅助码
  cmd[3] = snF;          // 多机同步运动标志
  cmd[4] = 0x6B;         // 校验字节
  
  // 发送命令
  uart_printf(huart, "%s", cmd);  // 使用传入的串口句柄发送数据
}	
	

void Emm_V5_Reset_CurPos_To_Zero(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x0A;                       // 功能码
  cmd[2] =  0x6D;                       // 辅助码
  cmd[3] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 4);
  uart_printf(&huart2,"%s",cmd);
}

/**
  * @brief    解除堵转保护
  * @param    addr  ：电机地址
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Reset_Clog_Pro(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x0E;                       // 功能码
  cmd[2] =  0x52;                       // 辅助码
  cmd[3] =  0x6B;                       // 校验字节
  
  // 发送命令
////  usart_SendCmd(cmd, 4);
  uart_printf(&huart2,"%s",cmd);
}



//// X轴电机数据处理函数
//void parse_x_motor_data(Emm_V5_Response_t *resp)
//{
//	// 根据功能码处理不同类型的数据
//	switch (resp->func)
//	{
//	case 0x35: // 读取实时转速
////		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 实时转速:%d RPM\r\n", resp->addr, resp->speed);
//		break;

//	case 0x36: // 读取实时位置
//		// 计算X轴电机绝对角度
//		x_motor_angle = calc_motor_angle(resp->dir, resp->position);

//		// 保存初始位置信息
//		if (!x_reference_initialized)
//		{
//			x_initial_position = resp->position;
//			x_initial_direction = resp->dir;
//			initial_position_saved = 1;
//			my_printf(&huart1, "初始位置已保存: X=%ld Y=%ld\r\n", x_initial_position, y_initial_position);
//		}

//		// 初始化参考位置或计算相对角度
//		if (!x_reference_initialized)
//		{
//			x_reference_position = resp->position;
//			x_reference_initialized = 1;
//			x_relative_angle = 0.0f;
//			DEBUG_PRINTF(&huart1, "X轴电机参考位置已初始化: %ld 脉冲\r\n", x_reference_position);
//		}
//		else
//		{
//			// 计算相对角度
//			x_relative_angle = calc_relative_angle(resp->dir, resp->position, x_reference_position);
//		}

////		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 实时位置:%ld 脉冲 绝对角度:%.2f° 相对角度:%.2f°\r\n",
////					 resp->addr, resp->position, x_motor_angle, x_relative_angle);
//		break;

//	case 0x1F: // 读取固件版本
//		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 固件版本:%s\r\n", resp->addr, resp->version);
//		break;

//	case 0x24: // 读取总线电压
//		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 总线电压:%d V\r\n", resp->addr, resp->voltage);
//		break;

//	case 0x27: // 读取相电流
//		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 相电流:%d mA\r\n", resp->addr, resp->current);
//		break;

//	case 0x33: // 读取电机状态
//		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 状态值:0x%02X\r\n", resp->addr, resp->status);
//		// 根据状态值进一步解析具体状态
//		if (resp->status & 0x01)
//			DEBUG_PRINTF(&huart1, "  X轴电机已使能\r\n");
//		if (resp->status & 0x02)
//			DEBUG_PRINTF(&huart1, "  X轴电机已到位\r\n");
//		if (resp->status & 0x04)
//			DEBUG_PRINTF(&huart1, "  X轴电机堵转保护\r\n");
//		break;

//	case 0x3B: // 读取回零状态
//		DEBUG_PRINTF(&huart1, "X轴电机地址:%d 回零状态:0x%02X\r\n", resp->addr, resp->origin_state);
//		// 根据回零状态值进一步解析
//		if (resp->origin_state == 0)
//			DEBUG_PRINTF(&huart1, "  X轴未处于回零状态\r\n");
//		else if (resp->origin_state == 1)
//			DEBUG_PRINTF(&huart1, "  X轴正在回零\r\n");
//		else if (resp->origin_state == 2)
//			DEBUG_PRINTF(&huart1, "  X轴回零完成\r\n");
//		else if (resp->origin_state == 3)
//			DEBUG_PRINTF(&huart1, "  X轴回零失败\r\n");
//		break;

//	default:
//		// 其他功能码，可直接访问resp中的结构体成员获取解析后的数据
//		// DEBUG_PRINTF(&huart1, "X轴电机地址:%d 功能码:0x%02X 已接收未处理\r\n", resp->addr, resp->func);
//		break;
//	}
//}
/**
  * @brief    读取系统参数
  * @param    addr  ：电机地址
  * @param    s     ：系统参数类型
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Read_Sys_Params(uint8_t addr, SysParams_t s)
{
  uint8_t i = 0;
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[i] = addr; ++i;                   // 地址

  switch(s)                             // 功能码
  {
    case S_VER  : cmd[i] = 0x1F; ++i; break;
    case S_RL   : cmd[i] = 0x20; ++i; break;
    case S_PID  : cmd[i] = 0x21; ++i; break;
    case S_VBUS : cmd[i] = 0x24; ++i; break;
    case S_CPHA : cmd[i] = 0x27; ++i; break;
    case S_ENCL : cmd[i] = 0x31; ++i; break;
    case S_TPOS : cmd[i] = 0x33; ++i; break;
    case S_VEL  : cmd[i] = 0x35; ++i; break;
    case S_CPOS : cmd[i] = 0x36; ++i; break;
    case S_PERR : cmd[i] = 0x37; ++i; break;
    case S_FLAG : cmd[i] = 0x3A; ++i; break;
    case S_ORG  : cmd[i] = 0x3B; ++i; break;
    case S_Conf : cmd[i] = 0x42; ++i; cmd[i] = 0x6C; ++i; break;
    case S_State: cmd[i] = 0x43; ++i; cmd[i] = 0x7A; ++i; break;
    default: break;
  }

  cmd[i] = 0x6B; ++i;                   // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, i);
  uart_printf(&huart2,"%s",cmd);
}

/**
  * @brief    修改开环/闭环控制模式
  * @param    addr     ：电机地址
  * @param    svF      ：是否存储标志，false为不存储，true为存储
  * @param    ctrl_mode：控制模式（对应屏幕上的P_Pul菜单），0是关闭脉冲输入引脚，1是开环模式，2是闭环模式，3是让En端口复用为多圈限位开关输入引脚，Dir端口复用为到位输出高电平功能
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Modify_Ctrl_Mode(uint8_t addr, bool svF, uint8_t ctrl_mode)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x46;                       // 功能码
  cmd[2] =  0x69;                       // 辅助码
  cmd[3] =  svF;                        // 是否存储标志，false为不存储，true为存储
  cmd[4] =  ctrl_mode;                  // 控制模式（对应屏幕上的P_Pul菜单），0是关闭脉冲输入引脚，1是开环模式，2是闭环模式，3是让En端口复用为多圈限位开关输入引脚，Dir端口复用为到位输出高电平功能
  cmd[5] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 6);
  uart_printf(&huart2,"%s",cmd);
}

/**
  * @brief    使能信号控制
  * @param    addr  ：电机地址
  * @param    state ：使能状态     ，true为使能电机，false为关闭电机
  * @param    snF   ：多机同步标志 ，false为不启用，true为启用
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_En_Control(uint8_t addr, bool state, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0xF3;                       // 功能码
  cmd[2] =  0xAB;                       // 辅助码
  cmd[3] =  (uint8_t)state;             // 使能状态
  cmd[4] =  snF;                        // 多机同步运动标志
  cmd[5] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 6);
  uart_printf(&huart2,"%s",cmd);
}



/**
  * @brief    速度模式
  * @param    addr：电机地址
  * @param    dir ：方向       ，0为CW，其余值为CCW
  * @param    vel ：速度       ，范围0 - 5000RPM
  * @param    acc ：加速度     ，范围0 - 255，注意：0是直接启动
  * @param    snF ：多机同步标志，false为不启用，true为启用
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Vel_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, bool snF)
{
  uint8_t cmd[16] = {0};

  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0xF6;                       // 功能码
  cmd[2] =  dir;                        // 方向
  cmd[3] =  (uint8_t)(vel >> 8);        // 速度(RPM)高8位字节
  cmd[4] =  (uint8_t)(vel >> 0);        // 速度(RPM)低8位字节
  cmd[5] =  acc;                        // 加速度，注意：0是直接启动
  cmd[6] =  snF;                        // 多机同步运动标志
  cmd[7] =  0x6B;                       // 校验字节
  
  // 发送命令
	uart_printf(&huart2,"%s",cmd);
//  usart_SendCmd(cmd, 8);  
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
void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF)
{
  uint8_t cmd[16] = {0};

  // 装载命令
  cmd[0]  =  addr;                      // 地址
  cmd[1]  =  0xFD;                      // 功能码
  cmd[2]  =  dir;                       // 方向
  cmd[3]  =  (uint8_t)(vel >> 8);       // 速度(RPM)高8位字节
  cmd[4]  =  (uint8_t)(vel >> 0);       // 速度(RPM)低8位字节 
  cmd[5]  =  acc;                       // 加速度，注意：0是直接启动
  cmd[6]  =  (uint8_t)(clk >> 24);      // 脉冲数(bit24 - bit31)
  cmd[7]  =  (uint8_t)(clk >> 16);      // 脉冲数(bit16 - bit23)
  cmd[8]  =  (uint8_t)(clk >> 8);       // 脉冲数(bit8  - bit15)
  cmd[9]  =  (uint8_t)(clk >> 0);       // 脉冲数(bit0  - bit7 )
  cmd[10] =  raF;                       // 相位/绝对标志，false为相对运动，true为绝对值运动
  cmd[11] =  snF;                       // 多机同步运动标志，false为不启用，true为启用
  cmd[12] =  0x6B;                      // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 13);
  uart_printf(&huart2,"%s",cmd);
//	
}


/**
  * @brief    立即停止（所有控制模式都通用）
  * @param    addr  ：电机地址
  * @param    snF   ：多机同步标志，false为不启用，true为启用
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Stop_Now(uint8_t addr, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0xFE;                       // 功能码
  cmd[2] =  0x98;                       // 辅助码
  cmd[3] =  snF;                        // 多机同步运动标志
  cmd[4] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 5);
}

/**
  * @brief    多机同步运动
  * @param    addr  ：电机地址
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Synchronous_motion(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0xFF;                       // 功能码
  cmd[2] =  0x66;                       // 辅助码
  cmd[3] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 4);
}

/**
  * @brief    设置单圈回零的零点位置
  * @param    addr  ：电机地址
  * @param    svF   ：是否存储标志，false为不存储，true为存储
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Origin_Set_O(uint8_t addr, bool svF)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x93;                       // 功能码
  cmd[2] =  0x88;                       // 辅助码
  cmd[3] =  svF;                        // 是否存储标志，false为不存储，true为存储
  cmd[4] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 5);
}

/**
  * @brief    修改回零参数
  * @param    addr  ：电机地址
  * @param    svF   ：是否存储标志，false为不存储，true为存储
  * @param    o_mode ：回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  * @param    o_dir  ：回零方向，0为CW，其余值为CCW
  * @param    o_vel  ：回零速度，单位：RPM（转/分钟）
  * @param    o_tm   ：回零超时时间，单位：毫秒
  * @param    sl_vel ：无限位碰撞回零检测转速，单位：RPM（转/分钟）
  * @param    sl_ma  ：无限位碰撞回零检测电流，单位：Ma（毫安）
  * @param    sl_ms  ：无限位碰撞回零检测时间，单位：Ms（毫秒）
  * @param    potF   ：上电自动触发回零，false为不使能，true为使能
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Origin_Modify_Params(uint8_t addr, bool svF, uint8_t o_mode, uint8_t o_dir, uint16_t o_vel, uint32_t o_tm, uint16_t sl_vel, uint16_t sl_ma, uint16_t sl_ms, bool potF)
{
  uint8_t cmd[32] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x4C;                       // 功能码
  cmd[2] =  0xAE;                       // 辅助码
  cmd[3] =  svF;                        // 是否存储标志，false为不存储，true为存储
  cmd[4] =  o_mode;                     // 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  cmd[5] =  o_dir;                      // 回零方向
  cmd[6]  =  (uint8_t)(o_vel >> 8);     // 回零速度(RPM)高8位字节
  cmd[7]  =  (uint8_t)(o_vel >> 0);     // 回零速度(RPM)低8位字节 
  cmd[8]  =  (uint8_t)(o_tm >> 24);     // 回零超时时间(bit24 - bit31)
  cmd[9]  =  (uint8_t)(o_tm >> 16);     // 回零超时时间(bit16 - bit23)
  cmd[10] =  (uint8_t)(o_tm >> 8);      // 回零超时时间(bit8  - bit15)
  cmd[11] =  (uint8_t)(o_tm >> 0);      // 回零超时时间(bit0  - bit7 )
  cmd[12] =  (uint8_t)(sl_vel >> 8);    // 无限位碰撞回零检测转速(RPM)高8位字节
  cmd[13] =  (uint8_t)(sl_vel >> 0);    // 无限位碰撞回零检测转速(RPM)低8位字节 
  cmd[14] =  (uint8_t)(sl_ma >> 8);     // 无限位碰撞回零检测电流(Ma)高8位字节
  cmd[15] =  (uint8_t)(sl_ma >> 0);     // 无限位碰撞回零检测电流(Ma)低8位字节 
  cmd[16] =  (uint8_t)(sl_ms >> 8);     // 无限位碰撞回零检测时间(Ms)高8位字节
  cmd[17] =  (uint8_t)(sl_ms >> 0);     // 无限位碰撞回零检测时间(Ms)低8位字节
  cmd[18] =  potF;                      // 上电自动触发回零，false为不使能，true为使能
  cmd[19] =  0x6B;                      // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 20);
}

/**
  * @brief    触发回零
  * @param    addr   ：电机地址
  * @param    o_mode ：回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  * @param    snF   ：多机同步标志，false为不启用，true为启用
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Origin_Trigger_Return(uint8_t addr, uint8_t o_mode, bool snF)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x9A;                       // 功能码
  cmd[2] =  o_mode;                     // 回零模式，0为单圈就近回零，1为单圈方向回零，2为多圈无限位碰撞回零，3为多圈有限位开关回零
  cmd[3] =  snF;                        // 多机同步运动标志，false为不启用，true为启用
  cmd[4] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 5);
}

/**
  * @brief    强制中断并退出回零
  * @param    addr  ：电机地址
  * @retval   地址 + 功能码 + 命令状态 + 校验字节
  */
void Emm_V5_Origin_Interrupt(uint8_t addr)
{
  uint8_t cmd[16] = {0};
  
  // 装载命令
  cmd[0] =  addr;                       // 地址
  cmd[1] =  0x9C;                       // 功能码
  cmd[2] =  0x48;                       // 辅助码
  cmd[3] =  0x6B;                       // 校验字节
  
  // 发送命令
//  usart_SendCmd(cmd, 4);
}

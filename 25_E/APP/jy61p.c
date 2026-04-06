#include "jy61p.h"

static uint8_t RxBuffer[11];/*接收数据数组*/
static volatile uint8_t RxState = 0;/*接收状态标志位*/
static uint8_t RxIndex = 0;/*接受数组索引*/
float Roll,Pitch,yaw;/*角度信息，如果只需要整数可以改为整数类型*/
#define PACKET_LENGTH 11

/**
 * @brief       数据包处理函数
 * @param       串口接收的数据RxData
 * @retval      无
 */
 
void jy61p_ReceiveData(uint8_t RxData)
{
	uint8_t i,sum=0;
	
	if (RxState == 0)	//等待包头
	{
		if (RxData == 0x55)	//收到包头
		{
			RxBuffer[RxIndex] = RxData;
			RxState = 1;
			RxIndex = 1; //进入下一状态
		}
	}
	
	else if (RxState == 1)
	{
		if (RxData == 0x53)	/*判断数据内容，修改这里可以改变要读的数据内容，0x53为角度输出*/
		{
			RxBuffer[RxIndex] = RxData;
			RxState = 2;
			RxIndex = 2; //进入下一状态
		}
	}
	
	else if (RxState == 2)	//接收数据
	{
		RxBuffer[RxIndex++] = RxData;
		if(RxIndex == 11)	//接收完成
		{
			for(i=0;i<10;i++)
			{
				sum = sum + RxBuffer[i]; //计算校验和
			}
			if(sum == RxBuffer[10])		//校验成功
			{
				/*计算数据，根据数据内容选择对应的计算公式*/
				Roll = ((uint16_t) ((uint16_t) RxBuffer[3] << 8 | (uint16_t) RxBuffer[2])) / 32768.0f * 180.0f;
				Pitch = ((uint16_t) ((uint16_t) RxBuffer[5] << 8 | (uint16_t) RxBuffer[4])) / 32768.0f * 180.0f;
				yaw = ((uint16_t) ((uint16_t) RxBuffer[7] << 8 | (uint16_t) RxBuffer[6])) / 32768.0f * 180.0f;
			}
			RxState = 0;
			RxIndex = 0; //读取完成，回到最初状态，等待包头
		}
	}
}

void Parse_JY61P_Buffer(uint8_t *buffer, uint16_t length)
{
    uint16_t i;

    for (i = 0; i <= length - PACKET_LENGTH; i++)
    {
        // 查找包头 0x55 和功能码 0x53（角度）
        if (buffer[i] == 0x55 && buffer[i + 1] == 0x53)
        {
            uint8_t sum = 0;
            for (uint8_t j = 0; j < 10; j++)
            {
                sum += buffer[i + j];
            }

            if (sum == buffer[i + 10])  // 校验成功
            {
                // 解码 Roll, Pitch, Yaw
//                uint16_t roll_raw  = (buffer[i + 3] << 8) | buffer[i + 2];
//                uint16_t pitch_raw = (buffer[i + 5] << 8) | buffer[i + 4];
//                uint16_t yaw_raw   = (buffer[i + 7] << 8) | buffer[i + 6];

//                Roll  = ((int16_t)roll_raw)  / 32768.0f * 180.0f;
//                Pitch = ((int16_t)pitch_raw) / 32768.0f * 180.0f;
//                Yaw   = ((int16_t)yaw_raw)   / 32768.0f * 180.0f;
							// 解码 Roll, Pitch, Yaw
                int16_t roll_raw  = (buffer[i + 3] << 8) | buffer[i + 2];
                int16_t pitch_raw = (buffer[i + 5] << 8) | buffer[i + 4];
                int16_t yaw_raw   = (buffer[i + 7] << 8) | buffer[i + 6];

                Roll  = ((int16_t)roll_raw)  / 32768.0f * 180.0f;
                Pitch = ((int16_t)pitch_raw) / 32768.0f * 180.0f;
                yaw   = ((int16_t)yaw_raw)   / 32768.0f * 180.0f;

///*计算数据，根据数据内容选择对应的计算公式*/
//				Roll = ((int16_t) ((int16_t) RxBuffer[3] << 8 | (int16_t) RxBuffer[2])) / 32768.0f * 180.0f;
//				Pitch = ((int16_t) ((int16_t) RxBuffer[5] << 8 | (int16_t) RxBuffer[4])) / 32768.0f * 180.0f;
//				Yaw = ((int16_t) ((int16_t) RxBuffer[7] << 8 | (int16_t) RxBuffer[6])) / 32768.0f * 180.0f;
                // 如果只处理第一个合法包，可以 return
                // return;
            }

            // 可选：跳过当前包，继续查找下一个
//             i += PACKET_LENGTH - 1; // 防止重叠帧干扰
        }
    }
}


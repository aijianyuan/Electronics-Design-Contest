#include "key_app.h"

uint8_t key_val = 0;  
uint8_t key_old = 0;  
uint8_t key_down = 0; 
uint8_t key_up = 0;   

uint8_t key_read(void)
{
  
  uint8_t temp = 0;  
  if (HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4) == GPIO_PIN_SET)temp = 1; 
      
  if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_SET)temp = 2;  
    
	
  return temp;
}

void key_task(void)
{
 
  key_val = key_read(); 
  key_down = key_val & (key_old ^ key_val);  
  key_up = ~key_val & (key_old ^ key_val);  
  key_old = key_val;
	
	if(key_down==1)
	{
			
	}
	else if(key_down==2)
	{
	
		ucLed[0]^=1;
		ucLed[1]^=1;
//		uart_printf(&huart2,"hello\r\n",uart_dma_buffer_uart[2]);
		Emm_V5_Vel_Control(0,0,10,0,false);
	}
	
	

}

//按键转态机 由于调度器有问题所以用的时候要自己定义long_press_ticks（调用长按逻辑看到底过去多少秒再改is_long_pressed）
//typedef struct {
//    GPIO_TypeDef *gpiox;
//    uint16_t pin;
//    uint16_t ticks;
//    uint8_t level;
//    uint8_t id;
//    uint8_t state;
//    uint8_t debouce_cnt;
//    uint8_t repeat;
//    uint8_t is_long_pressed;      // 标记是否达到长按2秒
//    uint16_t long_press_ticks;    // 长按阈值（2s = 200 ticks）
//} button;

//button btns[4]; // 按键数组

// 按键初始化函数
//void key_init(void)
//{
//  // 初始化第一个按键
//  btns[0].gpiox = GPIOB;    // 指定GPIO端口
//  btns[0].pin = GPIO_PIN_0; // 指定引脚
//  btns[0].level = 1;        // 设置初始电平
//  btns[0].id = 0;           // 设置按键ID
//	 btns[0].long_press_ticks = 30; // 2s = 200 * 10ms
//	
//  // 初始化第二个按键
//  btns[1].gpiox = GPIOB;
//  btns[1].pin = GPIO_PIN_1;
//  btns[1].level = 1;
//  btns[1].id = 1;
// btns[1].long_press_ticks = 30; // 2s = 200 * 10ms
//	
//  // 初始化第三个按键
//  btns[2].gpiox = GPIOB;
//  btns[2].pin = GPIO_PIN_2;
//  btns[2].level = 1;
//  btns[2].id = 2;
// btns[2].long_press_ticks = 30; // 2s = 200 * 10ms
//	
//  // 初始化第四个按键
//  btns[3].gpiox = GPIOA;
//  btns[3].pin = GPIO_PIN_0;
//  btns[3].level = 1;
//  btns[3].id = 3;
//   btns[3].long_press_ticks = 30; // 2s = 200 * 10ms
//}

//void key_task(button *btn) {
//    uint8_t gpio_level = HAL_GPIO_ReadPin(btn->gpiox, btn->pin);

//    // 去抖动处理
//    if (btn->level != gpio_level) {
//        if (++btn->debouce_cnt >= 3) { // 30ms去抖动
//            btn->level = gpio_level;
//            btn->debouce_cnt = 0;
//        }
//    } else {
//        btn->debouce_cnt = 0;
//    }

//    // 状态机
//    switch (btn->state) {
//        case 0: // 初始状态
//            if (btn->level == 0) { // 按键按下
//                btn->ticks = 0;
//                btn->is_long_pressed = 0;
//                btn->state = 1;
//            }
//            break;

//        case 1: // 按下状态
//            if (btn->level != 0) { // 按键松开
//                if (btn->is_long_pressed) {
//                    printf("长按2秒后抬起，ID=%d\n", btn->id);
//                } else {
//                    printf("单击，ID=%d\n", btn->id);
//                }
//                btn->state = 0;
//            } else { // 仍按住
//                if (btn->ticks >= btn->long_press_ticks) {
//                    if (!btn->is_long_pressed) {
//                        btn->is_long_pressed = 1;
//                        printf("长按2秒触发，ID=%d\n", btn->id); // 首次达到2秒
//                    }
//                    // 长按不松手的持续动作（例如每500ms执行一次）
//                    if ((btn->ticks % 50) == 0) { // 500ms = 50 * 10ms
//                        printf("长按持续中，ID=%d\n", btn->id);
//                    }
//                }
//                btn->ticks++;
//            }
//            break;
//    }
//}
//uint8_t long_flag;

//void key_state(void) {
//    static uint8_t combo_keys[2] = {0};      // 记录组合键ID
//    static uint8_t combo_triggered = 0;      // 标记组合键是否已触发
//    uint8_t long_press_count = 0;
//    uint8_t current_pressed_keys[2] = {0};   // 当前实际按下的按键ID
//    uint8_t current_pressed_count = 0;       // 当前实际按下的按键数量

//    // 检测所有按键的长按和实时按下状态
//    for (uint8_t i = 0; i < 4; i++) {
//        key_task(&btns[i]);
//        
//        // 统计长按的按键
//        if (btns[i].is_long_pressed) {
//            if (long_press_count < 2) {
//                combo_keys[long_press_count] = i;
//            }
//            long_press_count++;
//        }

//        // 统计当前实际按下的按键（未松手）
//        if (btns[i].level == 0) { // 0表示按下
//            if (current_pressed_count < 2) {
//                current_pressed_keys[current_pressed_count] = i;
//            }
//            current_pressed_count++;
//        }
//    }

//    // 双键长按组合检测（必须同时满足）：
//    // 1. 有两个按键处于长按状态（is_long_pressed=1）
//    // 2. 这两个按键当前实际处于按下状态（level=0）
//    if (long_press_count == 2 && current_pressed_count == 2) {
//        // 检查是否是目标组合键（如按键0和1）
//        uint8_t is_target_combo = (
//            (combo_keys[0] == 3 && combo_keys[1] == 2) || 
//            (combo_keys[0] == 2 && combo_keys[1] == 3)
//        );

//        if (is_target_combo && !combo_triggered) {
//            printf("uwTick-key34_2s_tick=%d\r\n",uwTick-key34_2s_tick);
//			state_init();
//            combo_triggered = 1; // 标记已触发
//        }
//    } else {
//        // 任一按键松手后，重置触发标记
//        if (current_pressed_count < 2) {
//            combo_triggered = 0;
//        }
//    }
//}


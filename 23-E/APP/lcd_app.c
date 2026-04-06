#include "lcd_app.h"

void LcdSprintf(uint8_t Line, char *format,...)
{
    char String[21];  
    va_list arg;      
    va_start(arg, format);  
    vsprintf(String, format, arg);  
    va_end(arg);  
    LCD_DisplayStringLine(Line,String);  
}


void lcd_proc(void)
{
	LcdSprintf(Line0 ,"move_state:%d ",move_state);
	
	
	LcdSprintf(Line2 ,"md[0]:%d g:%d   ",center_position[0],green_center_position[0]);
	LcdSprintf(Line3 ,"md[1]:%d g:%d   ",center_position[1],green_center_position[1]);

	LcdSprintf(Line5 ,"r:%d %d ",r_position[0],r_position[1]);
	
//	LcdSprintf(Line6 ,"distanc:%.2f ",distanc);
	LcdSprintf(Line7,"disG_R:%.2f  %d %d",back_distance,run_mode,green_start_flag);
	
}

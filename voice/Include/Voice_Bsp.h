#ifndef __VOICE_BSP_H__
#define __VOICE_BSP_H__

#include "main.h"

#define length 16


typedef enum
{
	mode0,//首页
	mode1,//测距
	mode2,//电量
	mode3,//位置
	mode4,//温湿度
	mode5//表情包
}mode_flag;


void start_voice(void);
void check_mode(void);



extern volatile mode_flag mode;
extern volatile uint16_t uart_Rxflag;


#endif /* __VOICE_BSP_H__ */

